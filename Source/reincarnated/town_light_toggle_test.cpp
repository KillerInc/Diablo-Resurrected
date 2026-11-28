#include "town_light_toggle.hpp"
#undef NDEBUG
#include <cassert>

int main()
{
	reincarnated::TownLightToggle state;
	assert(state.enabled() && !state.pending());
	assert(!state.press(true, false, 0));
	assert(state.enabled() && state.pending()); // Input cannot change a submitted frame.
	for (unsigned i = 1; i < 150; ++i)
		assert(!state.press(true, false, i));
	assert(!state.press(true, true, 200));
	assert(!state.press(false, false, 200)); // Classic does not change the request.
	state.commit();
	assert(!state.enabled() && !state.pending());
	assert(state.press(true, false, 200));
	assert(!state.enabled() && state.pending());
	state.commit();
	assert(state.enabled() && !state.pending());
	// A second accepted request before a frame boundary cancels the first.
	assert(!state.press(true, false, 400));
	assert(state.press(true, false, 550));
	assert(!state.pending());
	assert(state.press(true, false, 100)); // A backwards clock cannot bypass the guard.
}
