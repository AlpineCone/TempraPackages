/* What SDL needs of IBus, which gives it text from input methods. SDL talks to it over D-Bus
   and not with its library, so these numbers of the protocol are enough. The header of IBus
   itself needs all of GLib. */

#ifndef TEMPRA_SDL_IBUS
#define TEMPRA_SDL_IBUS

#include <limits.h> /* SDL expects PATH_MAX from it. */

enum
{
    IBUS_SHIFT_MASK = 1 << 0,
    IBUS_LOCK_MASK = 1 << 1,
    IBUS_CONTROL_MASK = 1 << 2,
    IBUS_MOD1_MASK = 1 << 3,
    IBUS_MOD2_MASK = 1 << 4,
    IBUS_MOD5_MASK = 1 << 7,
    IBUS_SUPER_MASK = 1 << 26,
    IBUS_META_MASK = 1 << 28,
    IBUS_RELEASE_MASK = 1 << 30,
};

enum
{
    IBUS_CAP_PREEDIT_TEXT = 1 << 0,
    IBUS_CAP_FOCUS = 1 << 3,
};

#endif
