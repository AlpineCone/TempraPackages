/* Asks the desktop over D-Bus whether it is dark. */

#include "SDL_internal.h"

#include "../src/core/linux/SDL_dbus.h"

#ifdef SDL_USE_LIBDBUS
#include "../src/core/linux/SDL_system_theme.c"
#endif
