# Packages for Tempra

Libraries by other people, ready to use in [Tempra](https://github.com/AlpineCone/Tempra). Tempra compiles their source code together with the program, for every system, without CMake or any other tool. Nothing has to be installed.

| Package | Version | What it is | License |
|---|---|---|---|
| [sdl](sdl) | 3.4.22 | Windows, input, sound and drawing, from [libsdl.org](https://libsdl.org) | zlib |

## Using one

In the folder of the project:

```
tempra add sdl
```

This copies the package into `libraries/sdl` and lists it in `project.tempra`, with a hash that makes sure that it stays exactly as it was copied. Only its own folder is downloaded. `tempra update` fetches a newer one, `tempra remove sdl` takes it away, and `tempra add --list` shows what there is. The editor does the same in *File > Packages…*.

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
for [SDL](sdl/README.md#turning-parts-off).

## Adding one

- Each package is a folder with a `project.tempra`, the license of the library, and a `README.md` that says where the files are from, which version they are, and what was left out.
- The files of the library stay as they are. Settings go into files of the package.
- `tests` is a program that uses the library. It runs on Linux, Windows and macOS, on x64 and ARM64, after every change.
- A package that needs another one here lists it by its folder: `packages = [Package { name = "sdl", path = "../sdl" }]`. `tempra add` then copies both.
