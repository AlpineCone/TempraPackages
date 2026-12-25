/* The files of SDL for file dialogs do not look at SDL_DIALOG_DISABLED. */

#include "SDL_internal.h"

#ifndef SDL_DIALOG_DISABLED
#include "../src/dialog/cocoa/SDL_cocoadialog.m"
#endif
