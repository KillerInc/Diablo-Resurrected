#include "town_wall_bindings.hpp"
#include <cassert>

int main()
{
    using namespace reincarnated;
    TownWallBindings bindings;
    const std::string header = "D1R_AUTHORED_TOWN_WALLS_V1\r\n";
    assert(ParseTownWallBindings(header + "10 22 1049 0\n23 22 1062 60\n", 61, 112, 112, bindings));
    assert(bindings.size() == 2 && bindings.at({ 23, 22, 1062 }) == 60);
    for (const auto *bad : { "-1 0 1049 0", "112 0 1049 0", "0 112 1049 0",
             "0 0 0 0", "0 0 65536 0", "0 0 1049 61", "0 0 1049 -1",
             "0 0 1049 0 trailing", "0 0 1049", "0 0 1049 0\n0 0 1049 1" }) {
        bindings.emplace(std::make_tuple(1, 1, 1U), 0);
        assert(!ParseTownWallBindings(header + bad, 61, 112, 112, bindings));
        assert(bindings.empty());
    }
    assert(!ParseTownWallBindings(header, 61, 112, 112, bindings));
    assert(!ParseTownWallBindings("wrong\n0 0 1049 0", 61, 112, 112, bindings));
    assert(!ParseTownWallBindings(header + "0 0 1049 0", 0, 112, 112, bindings));
    assert(ParseTownWallBindings(header + "0 0 1049 0\n0 0 1050 1\n", 61, 112, 112, bindings));
    // The native piece is part of the key: a changed town state must fall back.
    assert(bindings.count({ 0, 0, 1051 }) == 0);
    // The complete environment has more cells than the building-only pass.
    std::string town = header;
    for (int x = 0; x < 112; ++x)
        for (int z = 0; z < 112; ++z)
            town += std::to_string(x) + " " + std::to_string(z) + " 1 0\n";
    assert(ParseTownWallBindings(town, 1, 112, 112, bindings));
    assert(bindings.size() == 112 * 112);
    // State-specific entries still obey the bounded pack size atomically.
    for (unsigned piece = 2; piece <= 3842; ++piece)
        town += "0 0 " + std::to_string(piece) + " 0\n";
    assert(!ParseTownWallBindings(town, 1, 112, 112, bindings));
    assert(bindings.empty());
}
