#include "town_ground_variants.hpp"
#include <cassert>
int main()
{
    using namespace reincarnated;
    TownGroundVariants bindings;
    const std::string header = "D1R_TOWN_GROUND_VARIANTS_V1\r\n";
    assert(ParseTownGroundVariants(header + "37 79 17647 17648\n", 22344, 112, 112, bindings));
    for (unsigned piece = 0; piece < 16; ++piece) {
        assert(FindTownRandomGround(bindings, 37, 79, piece, piece * 2) == 17646);
        assert(FindTownRandomGround(bindings, 37, 79, piece, piece * 2 + 1) == 17647);
        assert(!FindTownRandomGround(bindings, 37, 79, piece, piece * 2 + 2));
    }
    assert(!FindTownRandomGround(bindings, 38, 79, 0, 0));
    assert(!FindTownRandomGround(bindings, 37, 79, 217, 510));
    for (const char *bad : { "-1 0 3585 3586", "112 0 3585 3586", "0 112 3585 3586",
             "0 0 3584 3586", "0 0 3585 22345", "0 0 3585", "0 0 3585 3586 extra",
             "0 0 3585 3586\n0 0 3587 3588" }) {
        assert(!ParseTownGroundVariants(header + bad, 22344, 112, 112, bindings));
        assert(bindings.empty());
    }
    assert(!ParseTownGroundVariants(header, 22344, 112, 112, bindings));
}
