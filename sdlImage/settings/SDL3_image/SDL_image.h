// The formats that SDL_image has. Its files include this one in place of the header that programs
// use, which comes at the end. Programs turn off formats with SDL_NO_AVIF and the like.
#ifndef SDL_IMAGE_SETTINGS_H
#define SDL_IMAGE_SETTINGS_H

#ifndef SDL_NO_AVIF
#define LOAD_AVIF 1
#define SAVE_AVIF 1
#endif
#ifndef SDL_NO_JXL
#define LOAD_JXL 1
#endif
// Without libpng, there are still pictures in PNG, but not animated ones.
#ifndef SDL_NO_LIBPNG
#define SDL_IMAGE_LIBPNG 1
#endif
#ifndef SDL_NO_TIFF
#define LOAD_TIF 1
#endif
#ifndef SDL_NO_WEBP
#define LOAD_WEBP 1
#define SAVE_WEBP 1
#endif

#ifdef __EMSCRIPTEN__
#include <stdlib.h> // Emscripten's own header has this one inside, and 'IMG.c' relies on that.
#endif

#endif

#include_next <SDL3_image/SDL_image.h>
