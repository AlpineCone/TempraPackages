/* The files of SDL for file dialogs do not look at SDL_DIALOG_DISABLED. */

#include "SDL_internal.h"

#ifndef SDL_DIALOG_DISABLED
#ifdef SDL_PLATFORM_WINDOWS
#include "../src/dialog/windows/SDL_windowsdialog.c"
#else
#include "../src/dialog/unix/SDL_unixdialog.c"
#endif
#endif
