/* The files of SDL for icons next to the clock do not look at SDL_TRAY_DUMMY. */

#include "SDL_internal.h"

#ifndef SDL_TRAY_DUMMY
#include "../src/tray/cocoa/SDL_tray.m"
#endif
