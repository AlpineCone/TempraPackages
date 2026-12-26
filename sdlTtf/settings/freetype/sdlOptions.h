// The options of FreeType, and HarfBuzz unless a program has turned it off.
#include <freetype/config/ftoption.h>

#ifndef SDL_NO_HARFBUZZ
#define FT_CONFIG_OPTION_USE_HARFBUZZ
#endif
