#pragma once

#include <array>
#include <cstdint>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace reincarnated {

// An offline artwork package, using native CEL runs and MIN ordering. These
// tables describe graphics only; they never replace the game's world or SOL.
struct NativeTownCell {
	uint16_t x, y, original, artwork;
};
struct NativeTownFrame {
	uint16_t id;
	uint8_t block, type, properties;
};
struct NativeTownData {
	uint32_t baseFrames = 0, basePieces = 0;
	std::vector<uint8_t> cells, leaves, properties;
	std::vector<std::array<uint32_t, 16>> pieces;
	std::vector<NativeTownFrame> frames;
	std::vector<NativeTownCell> replacements;
	std::vector<uint16_t> leafForPiece;
	uint32_t leafCount = 0;
};

inline uint16_t NativeTownU16(const uint8_t *p) { return uint16_t(p[0]) | (uint16_t(p[1]) << 8); }
inline uint32_t NativeTownU32(const uint8_t *p) { return uint32_t(NativeTownU16(p)) | (uint32_t(NativeTownU16(p + 2)) << 16); }

inline bool NativeTownCelOffsets(const std::vector<uint8_t> &bytes, uint32_t limit, std::vector<uint32_t> &offsets)
{
	if (bytes.size() < 12) return false;
	const uint32_t count = NativeTownU32(bytes.data());
	if (count == 0 || count > limit || 4 * (count + 2) > bytes.size()) return false;
	offsets.resize(count + 1);
	for (uint32_t i = 0; i <= count; ++i) {
		offsets[i] = NativeTownU32(bytes.data() + 4 * (i + 1));
		if (offsets[i] > bytes.size() || (i != 0 && offsets[i] < offsets[i - 1])) return false;
	}
	return offsets.front() == 4 * (count + 2) && offsets.back() == bytes.size();
}

inline bool NativeTownRuns(const uint8_t *p, const uint8_t *end, unsigned width, unsigned height)
{
	for (unsigned y = 0; y < height; ++y) {
		unsigned x = 0;
		while (x < width) {
			if (p == end) return false;
			const uint8_t command = *p++;
			if (command == 0 || command == 128) return false;
			const unsigned length = command < 128 ? command : 256 - command;
			if (length > width - x) return false;
			if (command < 128) {
				if (size_t(end - p) < length) return false;
				p += length; // Literal palette index zero is opaque too.
			}
			x += length;
		}
	}
	if (end - p > 3) return false;
	while (p != end) if (*p++ != 0) return false;
	return true;
}

inline bool ParseNativeTownData(std::string_view input, NativeTownData &output, std::string &error)
{
	const auto fail = [&](const char *message) { error = message; return false; };
	if (input.size() < 40 || input.size() > 32 * 1024 * 1024 || input.substr(0, 8) != std::string_view("D1RTWN2\0", 8)) return fail("invalid native town header");
	const auto *bytes = reinterpret_cast<const uint8_t *>(input.data());
	std::array<uint32_t, 8> h {};
	for (size_t i = 0; i < h.size(); ++i) h[i] = NativeTownU32(bytes + 8 + i * 4);
	const uint32_t baseFrames = h[0], celSize = h[1], minSize = h[2], leafSize = h[3], flagsSize = h[4], cellCount = h[5], leafMaps = h[6], basePieces = h[7];
	if (baseFrames == 0 || baseFrames > 16384 || minSize == 0 || minSize % 64 != 0 || flagsSize != minSize / 64 || flagsSize > 4096 || basePieces == 0 || basePieces > flagsSize || cellCount > 112 * 112 || leafMaps > flagsSize) return fail("invalid native town table sizes");
	const uint64_t size = 40ULL + celSize + minSize + leafSize + flagsSize + uint64_t(cellCount) * 8 + uint64_t(leafMaps) * 4;
	if (size != input.size()) return fail("truncated or trailing native town data");
	NativeTownData result;
	result.baseFrames = baseFrames;
	result.basePieces = basePieces;
	const uint8_t *p = bytes + 40;
	result.cells.assign(p, p + celSize); p += celSize;
	result.pieces.resize(flagsSize);
	for (auto &piece : result.pieces) {
		for (auto &value : piece) { value = NativeTownU32(p); p += 4; }
	}
	result.leaves.assign(p, p + leafSize); p += leafSize;
	result.properties.assign(p, p + flagsSize); p += flagsSize;
	std::vector<uint32_t> cellOffsets, leafOffsets;
	if (!NativeTownCelOffsets(result.cells, 16384, cellOffsets) || baseFrames >= cellOffsets.size()) return fail("invalid native terrain CEL offsets");
	if (!NativeTownCelOffsets(result.leaves, 1024, leafOffsets)) return fail("invalid native leaf CEL offsets");
	result.leafCount = uint32_t(leafOffsets.size() - 1);
	std::vector<int> types(cellOffsets.size(), -1), floorKinds(cellOffsets.size(), -1);
	for (size_t i = 0; i < result.pieces.size(); ++i) {
		for (unsigned block = 0; block < 16; ++block) {
			const uint32_t value = result.pieces[i][14 + (block & 1) - (block & 14)];
			if (value == 0) continue;
			const unsigned frame = value & 0xFFFFFF, type = value >> 24;
			if (frame == 0 || frame >= cellOffsets.size() || type > 5) return fail("native MIN reference outside CEL");
			const int floorKind = type == 1 && block < 2 && (result.properties[i] & 5) == 0 ? 1 + int(block) : 0;
			if (types[frame] != -1 && (types[frame] != int(type) || floorKinds[frame] != floorKind)) return fail("incompatible shared native fragment");
			if (types[frame] == -1) result.frames.push_back({ uint16_t(frame), uint8_t(block), uint8_t(type), result.properties[i] });
			types[frame] = int(type); floorKinds[frame] = floorKind;
		}
	}
	for (const auto &frame : result.frames) {
		const uint8_t *begin = result.cells.data() + cellOffsets[frame.id - 1], *end = result.cells.data() + cellOffsets[frame.id];
		if (frame.type == 1) {
			if (!NativeTownRuns(begin, end, 32, 32)) return fail("invalid native terrain pixel runs");
		} else if (size_t(end - begin) != (frame.type == 0 ? 1024U : frame.type < 4 ? 544U : 800U)) return fail("invalid native terrain shape size");
	}
	for (uint32_t i = 0; i < result.leafCount; ++i) {
		const uint8_t *begin = result.leaves.data() + leafOffsets[i], *end = result.leaves.data() + leafOffsets[i + 1];
		if (end - begin >= 10 && NativeTownU16(begin) == 10) {
			uint16_t last = 0;
			for (unsigned at = 0; at < 10; at += 2) {
				const uint16_t offset = NativeTownU16(begin + at);
				if (offset != 0 && (offset < last || offset > end - begin)) return fail("invalid native leaf slice offsets");
				if (offset != 0) last = offset;
			}
			begin += 10;
		}
		if (!NativeTownRuns(begin, end, 64, 224)) return fail("invalid native leaf pixel runs");
	}
	std::array<bool, 112 * 112> seenCells {};
	for (uint32_t i = 0; i < cellCount; ++i) {
		NativeTownCell cell { NativeTownU16(p), NativeTownU16(p + 2), NativeTownU16(p + 4), NativeTownU16(p + 6) }; p += 8;
		if (cell.x >= 112 || cell.y >= 112 || cell.original >= basePieces || cell.artwork >= flagsSize || seenCells[cell.y * 112 + cell.x]) return fail("invalid or duplicate native artwork cell");
		if (result.properties[cell.original] != result.properties[cell.artwork]) return fail("native artwork changes cell properties");
		seenCells[cell.y * 112 + cell.x] = true;
		result.replacements.push_back(cell);
	}
	result.leafForPiece.resize(flagsSize, 0);
	std::vector<bool> seenLeaves(flagsSize, false);
	for (uint32_t i = 0; i < leafMaps; ++i) {
		const uint16_t piece = NativeTownU16(p), frame = NativeTownU16(p + 2); p += 4;
		if (piece >= flagsSize || frame > result.leafCount || seenLeaves[piece]) return fail("invalid native delayed-leaf mapping");
		seenLeaves[piece] = true; result.leafForPiece[piece] = frame;
	}
	output = std::move(result);
	error.clear();
	return true;
}

} // namespace reincarnated
