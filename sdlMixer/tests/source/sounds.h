#include <SDL3/SDL.h>

/// The bytes of a file in 'sounds'. Most of them are the same tone. The others come from the tests of
/// libxmp and libgme.
SDL_IOStream *openSound(const char *name);
