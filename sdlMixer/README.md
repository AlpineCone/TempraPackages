# SDL_mixer

SDL_mixer 3.2.6 from https://github.com/libsdl-org/SDL_mixer, which plays and mixes music and sounds. Its license is in
`LICENSE.txt`. Tempra builds it from `project.tempra`, together with the libraries that it needs. Nothing has to be
installed.

```tempra
unsafe import c "SDL3/SDL.h" as sdl;
unsafe import c "SDL3_mixer/SDL_mixer.h" as mixing;
```

[The test](tests/source/main.tempra) plays a sound in every format.

## Formats

| Format | Read by | License | Turned off with |
|---|---|---|---|
| WAV, AIFF, AU, VOC | SDL_mixer | zlib | |
| FLAC | `src/dr_libs` | public domain or MIT | `SDL_NO_FLAC` |
| MP3 | `src/dr_libs` | public domain or MIT | `SDL_NO_MP3` |
| Ogg Vorbis | `src/stb_vorbis` | public domain or MIT | `SDL_NO_VORBIS` |
| Opus | `external/opus`, `external/opusfile`, `external/ogg` | BSD | `SDL_NO_OPUS` |
| WavPack | `external/wavpack` | BSD | `SDL_NO_WAVPACK` |
| Modules: MOD, S3M, XM, IT and more | `external/libxmp` | MIT | `SDL_NO_XMP` |
| MIDI | `src/timidity` | Artistic License or LGPL | `SDL_NO_TIMIDITY` |
| Consoles: NSF, SPC, GBS, VGM and more | `external/libgme` | **LGPL** | off, until `SDL_USE_GME` |

The names go into `definitions` of the project that uses the package. That needs the source files, which
`tempra update sdlMixer --sources` gets. The compiled library has everything but the music of old consoles.

- **`SDL_USE_GME`** turns on the music of old consoles. The license of that library, the LGPL, asks more of a
  program than the others: people who get the program must be able to exchange the library in it. Read
  `external/libgme/license.txt` first.
- **MIDI** files have only notes in them. The instruments are not in this package: SDL_mixer looks for them in the
  file that the variable `TIMIDITY_CFG` names, and in the places where Linux keeps `timidity.cfg`.

It is the same on Linux, Windows, macOS, Android and in browsers.

## What is left out

- FluidSynth, a second way to play MIDI, because it needs GLib.
- libFLAC, libvorbis, Tremor and mpg123. SDL_mixer has something smaller for each of their formats.

## Where the files are from

- `src`, `include` and `external` are from SDL_mixer. Nothing in them was changed. Tests, tools and files for other
  ways to build were left out.
- `settings` was written for this package.
- `tests/sounds` has a tone that was made for this package, `test.xm` from libxmp and `test.nsf` from libgme.
