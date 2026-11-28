#pragma once
#include <cstdint>

namespace reincarnated {
// Input only changes the requested state. Rendering commits it once, between
// frames. Each submission owns its copied uniforms; no asset reload is needed.
class TownLightToggle {
	bool requested = true, current = true, havePress = false;
	uint64_t lastPress = 0;

public:
	bool press(bool hd, bool repeat, uint64_t now)
	{
		if (!hd || repeat || (havePress && (now < lastPress || now - lastPress < 150))) return requested;
		havePress = true;
		lastPress = now;
		requested = !requested;
		return requested;
	}
	bool pending() const { return requested != current; }
	bool enabled() const { return current; }
	void commit() { current = requested; }
};
} // namespace reincarnated
