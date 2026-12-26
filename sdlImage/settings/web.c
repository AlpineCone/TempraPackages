// Emscripten can turn files into pictures before a program starts. Tempra has no such files, so SDL_image
// asks for them and gets none.
#include <emscripten/emscripten.h>
#include <stddef.h>

char *emscripten_get_preloaded_image_data(const char *path, int *w, int *h)
{
    return NULL;
}

char *emscripten_get_preloaded_image_data_from_FILE(FILE *file, int *w, int *h)
{
    return NULL;
}
