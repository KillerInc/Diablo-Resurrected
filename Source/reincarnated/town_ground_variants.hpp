#pragma once
#include <array>
#include <map>
#include <optional>
#include <sstream>
#include <string>
#include <string_view>
#include <utility>

namespace reincarnated {
using TownGroundVariants = std::map<std::pair<int, int>, std::array<unsigned, 2>>;
inline bool ParseTownGroundVariants(std::string_view text, unsigned frames, int width, int height, TownGroundVariants &result)
{
    result.clear();
    std::istringstream input { std::string(text) };
    std::string header;
    if (!std::getline(input, header)) return false;
    if (!header.empty() && header.back() == '\r') header.pop_back();
    if (header != "D1R_TOWN_GROUND_VARIANTS_V1" || !frames || width <= 0 || height <= 0) return false;
    TownGroundVariants pending;
    while (input >> std::ws && !input.eof()) {
        int x, z;
        unsigned left, right;
        if (!(input >> x >> z >> left >> right) || x < 0 || z < 0 || x >= width || z >= height
            || left < 3585 || right < 3585 || left > frames || right > frames
            || !pending.emplace(std::make_pair(x, z), std::array<unsigned, 2> { left - 1, right - 1 }).second) return false;
    }
    if (pending.empty()) return false;
    result = std::move(pending);
    return true;
}
inline std::optional<unsigned> FindTownRandomGround(const TownGroundVariants &bindings, int x, int z, unsigned piece, unsigned originalFrame)
{
    // Only the 16 interchangeable native grass pieces share this two-frame
    // layout. Other pieces and frames retain their state-specific bindings.
    if (piece >= 16 || originalFrame < piece * 2 || originalFrame >= piece * 2 + 2) return {};
    const auto found = bindings.find({ x, z });
    if (found == bindings.end()) return {};
    return found->second[originalFrame - piece * 2];
}
} // namespace reincarnated
