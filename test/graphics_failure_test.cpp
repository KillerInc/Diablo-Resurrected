// Compile appfat.cpp with native/game dialog and orderly-shutdown aliases.
// No GPU device is created or intentionally hung, and no real dialog opens.
#include "appfat.h"
#include <SDL3/SDL_messagebox.h>
#include <cstdio>
#include <cstdlib>
#include <string_view>

namespace {
std::string_view Mode;
unsigned GameDialogs = 0, NativeDialogs = 0;
void AtExit() { std::fputs("UNSAFE_ATEXIT\n", stderr); }
} // namespace

namespace devilution {
void FatalTestGameDialog(std::string_view, std::string_view, bool)
{
	std::fprintf(stderr, "GAME_DIALOG %u\n", ++GameDialogs);
	if (Mode == "recursive") DisplayFatalErrorAndExit("Nested failure", "Simulated error while drawing an error dialog");
}
void FatalTestQuit(int)
{
	std::fputs("ORDERLY_QUIT\n", stderr);
	std::fflush(stderr);
	std::_Exit(42);
}
bool FatalTestNetworkDestroy() { return true; }
} // namespace devilution

extern "C" bool SDLCALL FatalTestMessageBox(SDL_MessageBoxFlags, const char *, const char *, SDL_Window *)
{
	std::fprintf(stderr, "NATIVE_DIALOG %u\n", ++NativeDialogs);
	std::fflush(stderr);
	if (Mode == "native-reentry") devilution::GraphicsFatalErrorAndExit("Nested native failure", "synthetic", 2);
	return Mode != "native-fails";
}

int main(int argc, char **argv)
{
	Mode = argc > 1 ? argv[1] : "gpu";
	std::atexit(AtExit);
	if (Mode == "ordinary" || Mode == "recursive")
		devilution::DisplayFatalErrorAndExit("Synthetic error", "No real device failure");
	devilution::GraphicsFatalErrorAndExit(Mode == "gpu-empty" ? "" : "Simulated DXGI_ERROR_DEVICE_HUNG (0x887A0006)", "synthetic", 1);
}
