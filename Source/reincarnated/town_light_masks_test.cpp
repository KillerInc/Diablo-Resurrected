#include "town_light_masks.hpp"
#undef NDEBUG
#include <cassert>

int main()
{
	using namespace reincarnated;
	const std::string header = "D1R_TOWN_LIGHT_MASKS_V1\r\n";
	std::vector<TownLightMask> lights;
	assert(ParseTownLightMasks(header + "0 -8 120 4 1 .4 .1\n1 20 30 0 0 0 0\n", 2, lights));
	assert(lights.size() == 2 && lights[0].x == -8 && lights[0].tint[1] == .4f);
	for (const char *row : { "-1 0 0 1 1 1 1", "2 0 0 1 1 1 1", "0 131073 0 1 1 1 1",
	         "0 0 0 -1 1 1 1", "0 0 0 65 1 1 1", "0 0 0 nan 1 1 1", "0 0 0 1 1.1 1 1",
	         "0 0 0 1 1 1", "0 0 0 1 1 1 1 extra", "0 0 0 1 1 1 1\n0 0 0 2 1 1 1" }) {
		assert(!ParseTownLightMasks(header + row, 2, lights));
		assert(lights.empty());
	}
	assert(!ParseTownLightMasks(header, 2, lights));
	std::string tooMany = header;
	for (unsigned i = 0; i <= MaxTownLightMasks; ++i)
		tooMany += "0 " + std::to_string(i) + " 0 1 1 1 1\n";
	assert(!ParseTownLightMasks(tooMany, 1, lights));
	for (float value : { 0.f, .003f, .04f, .2f, .8f, 1.f })
		assert(std::abs(LinearLightToSrgb(SrgbToLinearLight(value)) - value) < .00001f);
	// Lighting multiplies material reflectance; it cannot paint over black or
	// replace fine texture contrast with the mask's colour.
	assert(LinearLightToSrgb(SrgbToLinearLight(0.f) * 8.f) == 0.f);
}
