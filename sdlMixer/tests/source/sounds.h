#include <SDL3/SDL.h>

/// The bytes of a file in 'sounds'. Most of them are the same tone. The others come from the tests of
/// libxmp and libgme.
SDL_IOStream *openSound(const char *name);

/// The compiled libraries are without the music of old consoles, so the test can leave that out too.
#ifdef SDL_USE_GME
enum { hasConsoles = 1 };
#else
enum { hasConsoles = 0 };
#endif
