#include "sounds.h"

static const unsigned char test_nsf[] = {
#embed "../sounds/test.nsf"
};
static const unsigned char test_xm[] = {
#embed "../sounds/test.xm"
};
static const unsigned char tone_aiff[] = {
#embed "../sounds/tone.aiff"
};
static const unsigned char tone_au[] = {
#embed "../sounds/tone.au"
};
static const unsigned char tone_flac[] = {
#embed "../sounds/tone.flac"
};
static const unsigned char tone_mp3[] = {
#embed "../sounds/tone.mp3"
};
static const unsigned char tone_ogg[] = {
#embed "../sounds/tone.ogg"
};
static const unsigned char tone_opus[] = {
#embed "../sounds/tone.opus"
};
static const unsigned char tone_voc[] = {
#embed "../sounds/tone.voc"
};
static const unsigned char tone_wav[] = {
#embed "../sounds/tone.wav"
};
static const unsigned char tone_wv[] = {
#embed "../sounds/tone.wv"
};

SDL_IOStream *openSound(const char *name)
{
    static const struct { const char *name; const void *bytes; size_t size; } files[] = {
        {"test.nsf", test_nsf, sizeof(test_nsf)},
        {"test.xm", test_xm, sizeof(test_xm)},
        {"tone.aiff", tone_aiff, sizeof(tone_aiff)},
        {"tone.au", tone_au, sizeof(tone_au)},
        {"tone.flac", tone_flac, sizeof(tone_flac)},
        {"tone.mp3", tone_mp3, sizeof(tone_mp3)},
        {"tone.ogg", tone_ogg, sizeof(tone_ogg)},
        {"tone.opus", tone_opus, sizeof(tone_opus)},
        {"tone.voc", tone_voc, sizeof(tone_voc)},
        {"tone.wav", tone_wav, sizeof(tone_wav)},
        {"tone.wv", tone_wv, sizeof(tone_wv)},
    };
    for (size_t i = 0; i < SDL_arraysize(files); ++i) {
        if (SDL_strcmp(files[i].name, name) == 0) {
            return SDL_IOFromConstMem(files[i].bytes, files[i].size);
        }
    }
    return NULL;
}
