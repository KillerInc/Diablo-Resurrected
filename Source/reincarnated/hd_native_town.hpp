#pragma once
#ifdef USE_SDL3
#include <cstddef>
#include <cstdint>
#include "engine/clx_sprite.hpp"
namespace devilution { struct MICROS; }
namespace reincarnated {
void LoadHdNativeTown(unsigned baseFrames, unsigned basePieces);
void ClearHdNativeTown();
bool HdNativeTownRequired();
bool HdNativeTownInvalid();
bool GetHdNativeTownCell(int x, int y, unsigned original, const devilution::MICROS *&pieces, const std::byte *&cells);
bool GetHdNativeTownLeaf(int x, int y, unsigned original, devilution::OptionalClxSprite &sprite);
} // namespace reincarnated
#endif
