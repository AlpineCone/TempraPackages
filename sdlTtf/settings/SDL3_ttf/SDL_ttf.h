// SDL_ttf's files include this one in place of the header that programs use, which comes at the
// end. Programs turn parts off with the names below.
#ifndef SDL_TTF_SETTINGS_H
#define SDL_TTF_SETTINGS_H

#ifndef SDL_NO_HARFBUZZ
#define TTF_USE_HARFBUZZ 1
#endif
#ifndef SDL_NO_PLUTOSVG
#define TTF_USE_PLUTOSVG 1
#endif

#endif

#include_next <SDL3_ttf/SDL_ttf.h>
