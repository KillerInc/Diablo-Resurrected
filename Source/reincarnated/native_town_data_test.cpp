// Synthetic native-format artwork only; no original game pixels or data.
#include "native_town_data.hpp"
#include <cassert>
#include <fstream>
#include <iostream>
#include <iterator>

using Bytes = std::vector<uint8_t>;
static void U16(Bytes &out, unsigned n) { out.push_back(uint8_t(n)); out.push_back(uint8_t(n >> 8)); }
static void U32(Bytes &out, unsigned n) { U16(out, n); U16(out, n >> 16); }
static void Set32(Bytes &out, size_t at, unsigned n) { for (unsigned i = 0; i < 4; ++i) out[at + i] = uint8_t(n >> (i * 8)); }
static Bytes Cel(const std::vector<Bytes> &frames)
{
	Bytes out; U32(out, unsigned(frames.size()));
	unsigned offset = unsigned((frames.size() + 2) * 4);
	for (const auto &frame : frames) { U32(out, offset); offset += unsigned(frame.size()); }
	U32(out, offset);
	for (const auto &frame : frames) out.insert(out.end(), frame.begin(), frame.end());
	return out;
}
static Bytes Leaf()
{
	Bytes out; U16(out, 10); for (unsigned i = 0; i < 4; ++i) U16(out, 0);
	out.insert(out.end(), { 1, 0, 193 }); // Opaque index zero, then 63 transparent pixels.
	for (unsigned y = 1; y < 224; ++y) out.push_back(192);
	return out;
}
static Bytes Fixture(bool runs = false, bool duplicateCell = false)
{
	const Bytes cel = Cel({ runs ? Bytes(32, 224) : Bytes(1024, 0) });
	const Bytes leaves = Cel({ Leaf(), Leaf() });
	Bytes min;
	for (unsigned piece = 0; piece < 2; ++piece)
		for (unsigned block = 0; block < 16; ++block) U32(min, block == 14 ? 1 | (runs ? (1U << 24) : 0) : 0);
	Bytes out { 'D', '1', 'R', 'T', 'W', 'N', '2', 0 };
	for (unsigned v : { 1U, unsigned(cel.size()), unsigned(min.size()), unsigned(leaves.size()), 2U, duplicateCell ? 2U : 1U, 2U, 1U }) U32(out, v);
	for (const auto *bytes : std::array<const Bytes *, 3> { &cel, &min, &leaves }) out.insert(out.end(), bytes->begin(), bytes->end());
	out.insert(out.end(), { 1, 1 });
	for (unsigned i = 0; i < (duplicateCell ? 2U : 1U); ++i) { U16(out, 2); U16(out, 3); U16(out, 0); U16(out, 1); }
	U16(out, 0); U16(out, 1); U16(out, 1); U16(out, 2);
	return out;
}
static bool Parse(const Bytes &bytes, reincarnated::NativeTownData &out)
{
	std::string error;
	return reincarnated::ParseNativeTownData(std::string_view(reinterpret_cast<const char *>(bytes.data()), bytes.size()), out, error);
}
static void Reject(const Bytes &bytes)
{
	reincarnated::NativeTownData out; out.baseFrames = 99;
	assert(!Parse(bytes, out));
	assert(out.baseFrames == 99); // Invalid input cannot partially replace live tables.
}
int main(int argc, char **argv)
{
	if (argc == 2) {
		std::ifstream file(argv[1], std::ios::binary);
		const std::string bytes((std::istreambuf_iterator<char>(file)), {});
		reincarnated::NativeTownData out; std::string error;
		if (!reincarnated::ParseNativeTownData(bytes, out, error)) { std::cerr << error << '\n'; return 1; }
		std::cout << "Validated native artwork: " << out.frames.size() << " referenced terrain frames, " << out.leafCount << " delayed leaves, " << out.replacements.size() << " cell references\n";
		return 0;
	}
	const auto good = Fixture();
	reincarnated::NativeTownData out;
	assert(Parse(good, out));
	assert(out.frames.size() == 1 && out.frames[0].type == 0);
	assert(out.basePieces == 1 && out.pieces.size() == 2);
	assert(out.leafForPiece[0] == 1 && out.leafForPiece[1] == 2);
	assert(out.replacements[0].x == 2 && out.replacements[0].artwork == 1);
	for (size_t size = 0; size < good.size(); ++size) Reject(Bytes(good.begin(), good.begin() + size));
	auto bad = good; bad[0] = 0; Reject(bad);
	bad = good; bad.push_back(0); Reject(bad);
	bad = good; Set32(bad, 12, 0xFFFFFFFF); Reject(bad);
	bad = good; Set32(bad, 44, 0); Reject(bad);
	bad = good; Set32(bad, 8, 0); Reject(bad);
	bad = good; Set32(bad, 36, 3); Reject(bad);
	Reject(Fixture(false, true));
	const unsigned celSize = reincarnated::NativeTownU32(good.data() + 12);
	const unsigned minSize = reincarnated::NativeTownU32(good.data() + 16);
	const unsigned leafSize = reincarnated::NativeTownU32(good.data() + 20);
	const size_t flags = 40 + celSize + minSize + leafSize;
	bad = good; bad[flags + 1] = 0; Reject(bad); // Collision/property mismatch.
	bad = good; bad[flags + 2] = 112; Reject(bad); // Cell outside native world.
	bad = good; bad[flags + 2 + 4] = 1; Reject(bad); // Not an original piece.
	bad = good; bad[flags + 2 + 6] = 2; Reject(bad); // Missing artwork piece.
	bad = good; bad.back() = 1; Reject(bad); // Leaf index outside the sheet.
	bad = good; bad[40 + celSize + 64 + 59] = 1; Reject(bad); // Same frame, incompatible encoding.
	bad = good; bad[40 + celSize + 59] = 6; Reject(bad); // Unknown native shape.
	assert(Parse(Fixture(true), out));
	// Native CEL permits both forms, matching the existing converter.
	bad = good;
	const size_t leafStart = 40 + celSize + minSize;
	const unsigned firstLeaf = reincarnated::NativeTownU32(bad.data() + leafStart + 4);
	bad.erase(bad.begin() + leafStart + firstLeaf, bad.begin() + leafStart + firstLeaf + 10);
	Set32(bad, 20, leafSize - 10);
	Set32(bad, leafStart + 8, reincarnated::NativeTownU32(good.data() + leafStart + 8) - 10);
	Set32(bad, leafStart + 12, reincarnated::NativeTownU32(good.data() + leafStart + 12) - 10);
	assert(Parse(bad, out));
	bad = Fixture(true); bad[52] = 0; Reject(bad);
	bad = Fixture(true); bad[52] = 33; Reject(bad);
	bad = good; bad[40 + celSize + minSize + 16 + 10] = 65; Reject(bad); // Leaf run crosses its row.
	std::cout << "Native town data validation passed\n";
}
