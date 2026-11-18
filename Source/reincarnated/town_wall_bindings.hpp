#pragma once
#include <map>
#include <sstream>
#include <string>
#include <string_view>
#include <tuple>
#include <utility>

namespace reincarnated {
using TownWallBindings = std::map<std::tuple<int, int, unsigned>, unsigned>;

// A bad private pack must never partially suppress the original scenery.
inline bool ParseTownWallBindings(std::string_view text, unsigned frames, int width, int height, TownWallBindings &result)
{
    result.clear();
    if (!frames || width <= 0 || height <= 0) return false;
    std::istringstream input { std::string(text) };
    std::string line;
    if (!std::getline(input, line)) return false;
    if (!line.empty() && line.back() == '\r') line.pop_back();
    if (line != "D1R_AUTHORED_TOWN_WALLS_V1") return false;
    TownWallBindings pending;
    while (std::getline(input, line)) {
        std::istringstream row(line);
        row >> std::ws;
        if (row.eof()) continue;
        int x, z;
        unsigned piece, frame;
        if (!(row >> x >> z >> piece >> frame)) return false;
        row >> std::ws;
        if (!row.eof() || x < 0 || x >= width || z < 0 || z >= height
            || !piece || piece > 65535 || frame >= frames || pending.size() >= 16384
            || !pending.emplace(std::make_tuple(x, z, piece), frame).second) return false;
    }
    if (pending.empty()) return false;
    result = std::move(pending);
    return true;
}
} // namespace reincarnated
