#include "hd_native_town.hpp"
#ifdef USE_SDL3
#include "native_town_data.hpp"
#include "gpu_terrain.hpp"
#include "hd_renderer.hpp"
#include "sheet_source.hpp"
#include "game_mode.hpp"
#include "levels/dun_tile_data.hpp"
#include "levels/reencode_dun_cels.hpp"
#include "utils/cel_to_clx.hpp"
#include "utils/log.hpp"
#include "utils/endian_write.hpp"
#include <algorithm>
#include <array>
#include <cstring>
#include <memory>
#include <optional>
#include <sstream>

namespace reincarnated {
namespace {
enum class Status { Missing, Invalid, Ready };
Status status = Status::Missing;
NativeTownData artwork;
std::unique_ptr<std::byte[]> cells;
std::vector<devilution::MICROS> pieces;
std::optional<devilution::OwnedClxSpriteList> leaves;
std::array<NativeTownCell, 112 * 112> replacements {};

bool SheetDimensions(const char *path, unsigned width, unsigned height, unsigned count, bool exact)
{
	AssetBytes metadata, layout;
	if (!GetHdAssetStore().readGpuWithLayout(path, metadata, layout)) return false;
	std::istringstream input(std::string(metadata.begin(), metadata.end()));
	std::string magic;
	unsigned density, columns, rows, w, h, pages;
	if (!(input >> magic >> density >> columns >> rows >> w >> h >> pages)
	    || magic != "D1R_GPU_SHEET_V1" || density != 4 || w != width || h != height
	    || columns == 0 || rows == 0 || columns > 4096 || rows > 4096 || pages == 0 || pages > 8) return false;
	const uint64_t frames = uint64_t(columns) * rows;
	return exact ? frames == count : frames >= count && frames <= 16384;
}

std::optional<unsigned> PieceAt(int x, int y, unsigned original)
{
	if (status != Status::Ready || !GpuTerrainActive() || GpuTerrainNativeCaptureActive()
	    || devilution::leveltype != devilution::DTYPE_TOWN || x < 0 || x >= 112 || y < 0 || y >= 112
	    || original >= artwork.basePieces) return std::nullopt;
	const auto &replacement = replacements[size_t(y) * 112 + x];
	const unsigned piece = replacement.original == original ? replacement.artwork : original;
	if (piece >= pieces.size() || artwork.properties[piece] != static_cast<uint8_t>(devilution::SOLData[original])) return std::nullopt;
	return piece;
}
} // namespace

void ClearHdNativeTown()
{
	status = Status::Missing;
	leaves.reset(); cells.reset(); pieces.clear(); artwork = {};
	replacements.fill({ 0, 0, UINT16_MAX, 0 });
}
bool HdNativeTownRequired() { return status != Status::Missing; }
bool HdNativeTownInvalid() { return status == Status::Invalid; }

void LoadHdNativeTown(unsigned baseFrames, unsigned basePieces)
{
	using namespace devilution;
	ClearHdNativeTown();
	if (leveltype != DTYPE_TOWN || basePieces == 0) return;
	AssetBytes bytes;
	if (!GetHdAssetStore().read("hd/levels/towndata/native-town.bin", bytes)) return;
	status = Status::Invalid; // A partial package falls back to original Classic art.
	NativeTownData pending;
	std::string error;
	if (!ParseNativeTownData(std::string_view(reinterpret_cast<const char *>(bytes.data()), bytes.size()), pending, error)) {
		Log("HD_NATIVE_TOWN_REJECTED {}", error); return;
	}
	if (pending.baseFrames != baseFrames || pending.basePieces != basePieces || basePieces > MAXTILES) {
		Log("HD_NATIVE_TOWN_REJECTED incompatible native source tables"); return;
	}
	for (unsigned i = 0; i < basePieces; ++i) {
		if (pending.properties[i] != static_cast<uint8_t>(SOLData[i])) {
			Log("HD_NATIVE_TOWN_REJECTED native properties differ at piece={}", i); return;
		}
	}
	const unsigned cellCount = NativeTownU32(pending.cells.data());
	if (!SheetDimensions("hd/levels/towndata/town.png", 32, 32, cellCount, false)
	    || !SheetDimensions("hd/levels/towndata/towns.png", 64, 224, pending.leafCount, true)) {
		Log("HD_NATIVE_TOWN_REJECTED compiled artwork dimensions differ"); return;
	}
	std::vector<std::pair<uint16_t, DunFrameInfo>> frames;
	for (const auto &frame : pending.frames)
		frames.emplace_back(frame.id, DunFrameInfo { frame.block, static_cast<TileType>(frame.type), static_cast<TileProperties>(frame.properties) });
	std::sort(frames.begin(), frames.end(), [](const auto &a, const auto &b) { return a.first < b.first; });
	auto pendingCells = std::make_unique<std::byte[]>(pending.cells.size());
	std::memcpy(pendingCells.get(), pending.cells.data(), pending.cells.size());
	ReencodeDungeonCels(pendingCells, frames);
	std::vector<MICROS> pendingPieces(pending.pieces.size());
	std::vector<uint16_t> remap(cellCount + 1, 0);
	for (size_t i = 0; i < frames.size(); ++i) remap[frames[i].first] = uint16_t(i + 1);
	// Native primitives still use sixteen small frame references per piece.
	// Their prebuilt CEL index views point into the shared re-encoded data.
	constexpr size_t ViewBytes = 18 * sizeof(uint32_t);
	const size_t prefixBytes = pendingPieces.size() * ViewBytes;
	const size_t encodedBytes = NativeTownU32(reinterpret_cast<const uint8_t *>(pendingCells.get()) + 4 * (frames.size() + 1));
	auto indexedCells = std::make_unique<std::byte[]>(prefixBytes + encodedBytes);
	std::memcpy(indexedCells.get() + prefixBytes, pendingCells.get(), encodedBytes);
	const auto *encoded = reinterpret_cast<const uint8_t *>(indexedCells.get() + prefixBytes);
	for (size_t i = 0; i < pendingPieces.size(); ++i) {
		auto *view = reinterpret_cast<uint8_t *>(indexedCells.get()) + i * ViewBytes;
		WriteLE32(view, 16);
		for (unsigned block = 0; block < 16; ++block) {
			const uint32_t value = pending.pieces[i][14 + (block & 1) - (block & 14)];
			const unsigned frame = value & 0xFFFFFF, type = value >> 24;
			pendingPieces[i].mt[block].data = value == 0 ? 0 : uint16_t((type << 12) | (block + 1));
			const size_t offset = frame == 0 ? 0 : NativeTownU32(encoded + 4 * remap[frame]);
			WriteLE32(view + 4 * (block + 1), uint32_t(prefixBytes + offset - i * ViewBytes));
		}
		WriteLE32(view + 17 * 4, uint32_t(prefixBytes + encodedBytes - i * ViewBytes));
	}
	auto annotated = AnnotateSheetSource(CelToClx(pending.leaves.data(), pending.leaves.size(), PointerOrValue<uint16_t> { uint16_t(64) }), "levels/towndata/towns");
	if (annotated.isSheet() || annotated.list().numSprites() != pending.leafCount) {
		Log("HD_NATIVE_TOWN_REJECTED incompatible delayed leaves"); return;
	}
	auto pendingLeaves = std::move(annotated).list();
	artwork = std::move(pending); cells = std::move(indexedCells); pieces = std::move(pendingPieces); leaves.emplace(std::move(pendingLeaves));
	for (const auto &cell : artwork.replacements) replacements[size_t(cell.y) * 112 + cell.x] = cell;
	RegisterAdditionalGpuTerrain(cells.get() + prefixBytes, frames);
	status = Status::Ready;
	Log("HD_NATIVE_TOWN_READY terrain_frames={} leaf_frames={} artwork_pieces={} cell_references={} native_order=1 classic_untouched=1",
	    cellCount, artwork.leafCount, pieces.size(), artwork.replacements.size());
	// Runtime keeps re-encoded native data, not duplicate raw authoring buffers.
	artwork.cells.clear(); artwork.cells.shrink_to_fit(); artwork.leaves.clear(); artwork.leaves.shrink_to_fit(); artwork.pieces.clear(); artwork.pieces.shrink_to_fit();
}

bool GetHdNativeTownCell(int x, int y, unsigned original, const devilution::MICROS *&outPieces, const std::byte *&outCells)
{
	const auto piece = PieceAt(x, y, original);
	if (!piece) return false;
	outPieces = &pieces[*piece]; outCells = cells.get() + size_t(*piece) * 18 * sizeof(uint32_t);
	return true;
}
bool GetHdNativeTownLeaf(int x, int y, unsigned original, devilution::OptionalClxSprite &sprite)
{
	const auto piece = PieceAt(x, y, original);
	if (!piece) return false;
	sprite = {};
	const unsigned frame = artwork.leafForPiece[*piece];
	if (frame != 0) sprite = (*leaves)[frame - 1];
	return true;
}
} // namespace reincarnated
#endif
