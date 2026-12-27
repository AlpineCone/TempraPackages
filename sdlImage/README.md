# SDL_image

SDL_image 3.4.8 from https://github.com/libsdl-org/SDL_image, which reads and writes pictures. Its license is in
`LICENSE.txt`. Tempra builds it from `project.tempra`, together with the libraries that it needs. Nothing has to be
installed.

```tempra
unsafe import c "SDL3/SDL.h" as sdl;
unsafe import c "SDL3_image/SDL_image.h" as image;
```

`image.IMG_Load("cat.png")` reads a picture in any of the formats. [The test](tests/source/main.tempra) reads and
writes all of them.

## Formats

| Format | Reads | Writes | Library | License | Turned off with |
|---|---|---|---|---|---|
| BMP, CUR, ICO, TGA | yes | yes | | | |
| GIF, ANI | yes, also moving | yes, also moving | | | |
| LBM, PCX, PNM, QOI, XCF, XPM, XV | yes | | | | |
| SVG | yes | | in `src` | zlib | |
| JPEG | yes | yes | in `src` | public domain | |
| PNG | yes, also moving | yes, also moving | libpng 1.6, zlib 1.3 | libpng, zlib | `SDL_NO_LIBPNG` |
| WebP | yes, also moving | yes, also moving | libwebp | BSD | `SDL_NO_WEBP` |
| AVIF | yes, also moving | yes, also moving | libavif, dav1d, aom | BSD | `SDL_NO_AVIF` |
| JPEG XL | yes | | libjxl, Brotli, Highway | BSD, MIT, Apache | `SDL_NO_JXL` |
| TIFF | yes | | libtiff, libjpeg, zlib | libtiff, IJG, zlib | `SDL_NO_TIFF` |

It is the same on Linux, Windows, macOS, Android and in browsers.

A program that needs less gets smaller this way. The names go into `definitions` of the project that uses the
package. That needs the source files, which `tempra update sdlImage --sources` gets, because the compiled library
has everything. **AVIF and JPEG XL are by far the largest**, so turn them off if you do not need them. Without libpng,
there are still pictures in PNG, but not moving ones.

Pictures in AVIF take longer to read and write than with other builds. The fast parts of dav1d and aom are written
for another assembler, so this package has all of it in C.

## Where the files are from

- `src`, `include` and `external` are from SDL_image. Nothing in them was changed. Tests, tools, assembly and files
  for other ways to build were left out, and so were the ways to read pictures with Windows or macOS.
- `settings` was written for this package. `settings/aom`, `settings/tiff` and `settings/png` have what the builds of
  these libraries make.
- `tests/samples` is from the tests of SDL_image.
