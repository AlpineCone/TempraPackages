# SDL_ttf

SDL_ttf 3.2.2 from https://github.com/libsdl-org/SDL_ttf, which draws text with fonts in TrueType, OpenType
and other formats. Its license is in `LICENSE.txt`. Tempra builds it from `project.tempra`, together with the
libraries that it needs. Nothing has to be installed.

```tempra
unsafe import c "SDL3/SDL.h" as sdl;
unsafe import c "SDL3_ttf/SDL_ttf.h" as ttf;
```

`ttf.TTF_Init()` starts it, and `ttf.TTF_OpenFont` opens a font from a file. [The test](tests/source/main.tempra)
draws text in several ways, with a font that is inside of the program.

## What is in it

| Folder | Version | What it does | License |
|---|---|---|---|
| `external/freetype` | 2.13.2 | Draws the letters | FreeType License |
| `external/harfbuzz` | 8.5.0 | Puts letters together, as Arabic, Hindi and many other languages need it, and ligatures | MIT |
| `external/plutosvg`, `external/plutovg` | from SDL_ttf | Letters in color, such as emoji in SVG | MIT |

It is the same on Linux, Windows, macOS, Android and in browsers. In a page there are no files, so a font has to be
inside of the program: `ttf.TTF_OpenFontIO` opens it, as in the test.

## Turning parts off

A program that needs less gets smaller this way. The names go into `definitions` of the project that uses the
package. That needs the source files, which `tempra update sdlTtf --sources` gets:

| Name | What it turns off |
|---|---|
| `SDL_NO_HARFBUZZ` | HarfBuzz. Languages such as English and Greek do not need it |
| `SDL_NO_PLUTOSVG` | Letters in SVG |

## Where the files are from

- `src`, `include` and `external` are from SDL_ttf. Nothing in them was changed. Tests, tools and files for other
  ways to build were left out.
- `settings` was written for this package.
- `tests/Roboto-Regular.abc.ttf` is from the tests of HarfBuzz, and has only three letters.
