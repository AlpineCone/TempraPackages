# Packages for Tempra

Third party libraries from C or C++, ready to use in [Tempra](https://github.com/AlpineCone/Tempra). They are compiled already, for Linux, Windows, macOS and Android on x64 and ARM64, and for the web. Tempra can also compile their source code together with the program, without CMake or any other tool. Nothing has to be installed.

| Package | Version | What it is | License |
|---|---|---|---|
| [box2d](box2d) | 3.2.0 | Physics in two dimensions, from [box2d.org](https://box2d.org) | MIT |
| [box3d](box3d) | 0.1.0 | Physics in three dimensions, from the author of Box2D | MIT |
| [jolt](jolt) | 5.7.0 | Physics in three dimensions, with characters, vehicles and soft bodies, from [Jolt](https://github.com/jrouwe/JoltPhysics) | MIT |
| [sdl](sdl) | 3.4.22 | Windows, input, sound and drawing, from [libsdl.org](https://libsdl.org) | zlib |
| [sdlImage](sdlImage) | 3.4.8 | Pictures in PNG, JPEG, WebP, AVIF, JPEG XL, TIFF, GIF, SVG and more | zlib, and [others](sdlImage/README.md#formats) like it |
| [sdlMixer](sdlMixer) | 3.2.6 | Music and sounds in FLAC, MP3, Ogg Vorbis, Opus, WAV, MIDI and more | zlib, and [others](sdlMixer/README.md#formats) like it |
| [sdlNet](sdlNet) | 3.2.0 | Connections over a network | zlib |
| [sdlShadercross](sdlShadercross) | main of 2026-12-18 | Shaders in HLSL or SPIR-V for Direct3D, Vulkan and Metal | zlib, and [others](sdlShadercross/README.md#where-the-files-are-from) like it |
| [sdlTtf](sdlTtf) | 3.2.2 | Text from fonts, also with emoji and in every script | zlib, and [others](sdlTtf/README.md) like it |

## Using one

In the folder of the project:

```
tempra add sdl
```

This copies the headers and the library for this computer into `libraries/sdl` and lists the package in `project.tempra`, with a hash that makes sure that it stays exactly as it was copied. `tempra update --missing --target arm64-linux` gets the library for one more system. `tempra update` fetches a newer one, `tempra remove sdl` takes it away, and `tempra add --list` shows what there is. The editor does the same in *File > Packages…*.

`tempra add sdl --sources` gets the source files, and Tempra compiles them with the program. `tempra update sdl --sources` changes a project to them later, and `--prebuilt` changes back.

From then on the headers can be imported, and code completion knows everything in them:

```tempra
unsafe import c "SDL3/SDL.h" as sdl;

void main()
{
    if (!sdl.SDL_Init(sdl.SDL_INIT_VIDEO))
    {
        return;
    }
    defer sdl.SDL_Quit();
    val window = sdl.SDL_CreateWindow("Hello", 800, 600, sdl.SDL_WINDOW_RESIZABLE);
    sdl.SDL_Delay(2000);
    sdl.SDL_DestroyWindow(window);
}
```

Packages can have parts that a program does not need. Their README says how to turn them off, as it does
for [SDL](sdl/README.md#turning-parts-off). That needs the source files.

## Adding one

- Each package is a folder with a `project.tempra`, the license of the library, and a `README.md` that says where the files are from, which version they are, and what was left out.
- The files of the library stay as they are. Settings go into files of the package.
- `tests` is a program that uses the library. It runs on Linux, Windows and macOS, on x64 and ARM64, after every change.
- After every change on the main branch, [a workflow](.github/workflows/libraries.yml) compiles the packages that are new, runs their tests with the libraries, and makes a release for each. Until that is done, `tempra add` gets the source files. Macros that change a package have to begin with `SDL_NO_` or `SDL_USE_`, or stand in that workflow. A program that defines one gets the source files.
- `includeFolders` of the project are for programs, and those of its parts for the files of the library. Only the first ones go with the compiled libraries.
- A package that needs another one here lists it by its folder: `packages = [Package { name = "sdl", path = "../sdl" }]`. `tempra add` then copies both.
