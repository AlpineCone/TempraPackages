#include "font.h"

static const unsigned char font[] = {
#embed "../Roboto-Regular.abc.ttf"
};

SDL_IOStream *openFont(void)
{
    return SDL_IOFromConstMem(font, sizeof(font));
}
