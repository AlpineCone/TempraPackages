// SDL_mixer's files include this one in place of the header that programs use, which comes at the
// end. Its project file turns all formats on, and programs turn them off here.
#ifdef SDL_NO_FLAC
#undef DECODER_FLAC_DRFLAC
#endif
#ifdef SDL_NO_MP3
#undef DECODER_MP3_DRMP3
#endif
#ifdef SDL_NO_OPUS
#undef DECODER_OPUS
#endif
#ifdef SDL_NO_TIMIDITY
#undef DECODER_MIDI_TIMIDITY
#endif
#ifdef SDL_NO_VORBIS
#undef DECODER_OGGVORBIS_STB
#endif
#ifdef SDL_NO_WAVPACK
#undef DECODER_WAVPACK
#endif
#ifdef SDL_NO_XMP
#undef DECODER_MOD_XMP
#endif
// The license of this one, the LGPL, asks more of programs than the others.
#ifndef SDL_USE_GME
#undef DECODER_GME
#endif

#include_next <SDL3_mixer/SDL_mixer.h>
