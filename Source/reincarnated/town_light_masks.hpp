#pragma once
#include <array>
#include <cmath>
#include <cstddef>
#include <set>
#include <sstream>
#include <string>
#include <string_view>
#include <tuple>
#include <utility>
#include <vector>

namespace reincarnated {
constexpr size_t MaxTownLightMasks = 32;
struct TownLightMask {
	unsigned frame;
	int x, y;
	float strength;
	std::array<float, 3> tint;
};

// Optional light assets are transactional: malformed input never leaves a
// partially lit scene, and never changes the native scenery/occupancy bindings.
inline bool ParseTownLightMasks(std::string_view text, unsigned frames, std::vector<TownLightMask> &result)
{
	result.clear();
	std::istringstream input { std::string(text) };
	std::string line;
	if (!std::getline(input, line)) return false;
	if (!line.empty() && line.back() == '\r') line.pop_back();
	if (line != "D1R_TOWN_LIGHT_MASKS_V1" || !frames) return false;
	std::vector<TownLightMask> pending;
	std::set<std::tuple<unsigned, int, int>> used;
	while (std::getline(input, line)) {
		std::istringstream row(line);
		row >> std::ws;
		if (row.eof()) continue;
		TownLightMask light {};
		if (!(row >> light.frame >> light.x >> light.y >> light.strength >> light.tint[0] >> light.tint[1] >> light.tint[2])) return false;
		row >> std::ws;
		if (!row.eof() || light.frame >= frames || light.x < -131072 || light.x > 131072
		    || light.y < -131072 || light.y > 131072 || !std::isfinite(light.strength)
		    || light.strength < 0 || light.strength > 64 || pending.size() >= MaxTownLightMasks
		    || !used.emplace(light.frame, light.x, light.y).second) return false;
		for (float channel : light.tint)
			if (!std::isfinite(channel) || channel < 0 || channel > 1) return false;
		pending.push_back(light);
	}
	if (pending.empty()) return false;
	result = std::move(pending);
	return true;
}

inline float SrgbToLinearLight(float value)
{
	return value <= 0.04045f ? value / 12.92f : std::pow((value + 0.055f) / 1.055f, 2.4f);
}
inline float LinearLightToSrgb(float value)
{
	return value <= 0.0031308f ? value * 12.92f : 1.055f * std::pow(value, 1.0f / 2.4f) - 0.055f;
}
} // namespace reincarnated
