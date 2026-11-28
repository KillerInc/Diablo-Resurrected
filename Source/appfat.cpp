/**
 * @file appfat.cpp
 *
 * Implementation of error dialogs.
 */

#include <atomic>
#include <config.h>
#include <cstdio>
#include <cstdlib>
#include <string>

#ifdef USE_SDL3
#include <SDL3/SDL_log.h>
#include <SDL3/SDL_messagebox.h>
#include <SDL3/SDL_thread.h>
#include <SDL3/SDL_timer.h>
#else
#include <SDL.h>

#ifdef USE_SDL1
#include "utils/sdl2_to_1_2_backports.h"
#endif
#include "utils/sdl_compat.h"
#endif

#include "diablo.h"
#include "dvlnet/leaveinfo.hpp"
#include "multi.h"
#include "storm/storm_net.hpp"
#include "utils/format.hpp"
#include "utils/language.h"
#include "utils/sdl_thread.h"
#include "utils/str_cat.hpp"
#include "utils/ui_fwd.h"

namespace devilution {

namespace {

/** Set to true when a fatal error is encountered and the application should shut down. */
bool Terminating = false;

/** Thread id of the last callee to FreeDlg(). */
SDL_ThreadID CleanupThreadId;
std::atomic<unsigned> FatalReports { 0 };
std::atomic<bool> NativeFatalStarted { false };

[[noreturn]] void NativeFatalExit(std::string_view title, std::string_view body, bool showDialog)
{
	if (!showDialog || NativeFatalStarted.exchange(true, std::memory_order_relaxed))
		std::_Exit(EXIT_FAILURE);
#ifndef USE_SDL1
	SDL_LogCritical(SDL_LOG_CATEGORY_APPLICATION, "%.*s: %.*s", static_cast<int>(title.size()), title.data(), static_cast<int>(body.size()), body.data());
#endif
	std::fprintf(stderr, "%.*s: %.*s\n", static_cast<int>(title.size()), title.data(), static_cast<int>(body.size()), body.data());
	std::fflush(stderr);
#ifndef USE_SDL1
	if (showDialog) {
		const std::string caption(title), message(body);
		// No parent window: do not depend on a failed fullscreen/GPU window.
		SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, caption.c_str(), message.c_str(), nullptr);
	}
#endif
	// Normal teardown waits on the GPU and can itself fail after device loss.
	// The OS releases resources; no game frame or save is attempted here.
	std::_Exit(EXIT_FAILURE);
}

/**
 * @brief Cleans up after a fatal application error.
 */
void FreeDlg()
{
	if (Terminating && CleanupThreadId != this_sdl_thread::get_id())
		SDL_Delay(20000);

	Terminating = true;
	CleanupThreadId = this_sdl_thread::get_id();

	if (gbIsMultiplayer) {
		if (SNetLeaveGame(leaveinfo_t::LEAVE_EXIT))
			SDL_Delay(2000);
	}

	SNetDestroy();
}

} // namespace

void DisplayFatalErrorAndExit(std::string_view title, std::string_view body)
{
	const unsigned previous = FatalReports.fetch_add(1, std::memory_order_relaxed);
	if (previous != 0) NativeFatalExit(title, body, previous == 1);
	FreeDlg();
	UiErrorOkDialog(title, body);
	diablo_quit(1);
}

void GraphicsFatalErrorAndExit(std::string_view error, std::string_view file, int line)
{
	const unsigned previous = FatalReports.fetch_add(1, std::memory_order_relaxed);
	if (error.empty()) error = "The graphics API failed without providing an error description.";
	const std::string message = StrCat("Rendering has stopped. The game must close.\n\n", error,
	    "\n\n", file, ":", line);
	NativeFatalExit("Graphics error", message, previous < 2);
}

void app_fatal(std::string_view str)
{
	DisplayFatalErrorAndExit(_("Error"), str);
}

#ifdef _DEBUG
void assert_fail(int nLineNo, const char *pszFile, const char *pszFail)
{
	app_fatal(StrCat("assertion failed (", pszFile, ":", nLineNo, ")\n", pszFail));
}
#endif

void ErrDlg(const char *title, std::string_view error, std::string_view logFilePath, int logLineNr)
{
	DisplayFatalErrorAndExit(
	    title,
	    FormatRuntime(_(/* TRANSLATORS: Error message that displays relevant information for bug report */ "{:s}\n\nThe error occurred at: {:s} line {:d}"),
	        error, logFilePath, logLineNr));
}

void InsertCDDlg(std::string_view archiveName)
{
	DisplayFatalErrorAndExit(_("Data File Error"),
	    FormatRuntime(_("Unable to open main data archive ({:s}).\n"
	                    "\n"
	                    "Make sure that it is in the game folder."),
	        archiveName));
}

void DirErrorDlg(std::string_view error)
{
	DisplayFatalErrorAndExit(
	    _("Read-Only Directory Error"),
	    FormatRuntime(_(/* TRANSLATORS: Error when Program is not allowed to write data */ "Unable to write to location:\n{:s}"),
	        error));
}

} // namespace devilution
