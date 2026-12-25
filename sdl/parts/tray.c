/* The files of SDL for icons next to the clock do not look at SDL_TRAY_DUMMY. */

#include "SDL_internal.h"

#ifndef SDL_TRAY_DUMMY
#ifdef SDL_PLATFORM_WINDOWS
#include "../src/tray/windows/SDL_tray.c"
#else
#include "../src/tray/unix/SDL_tray.c"
#endif
#endif
