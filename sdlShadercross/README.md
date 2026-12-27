# SDL_shadercross

SDL_shadercross from https://github.com/libsdl-org/SDL_shadercross, which turns shaders into the form that each
graphics card wants. A program can then have its shaders in HLSL and use them with SDL's GPU functions everywhere. Its
license is in `LICENSE.txt`. Tempra builds it from `project.tempra`, together with DXC, the compiler of Microsoft for
HLSL. Nothing has to be installed, and a program needs no other files.

```tempra
unsafe import c "SDL3/SDL.h" as sdl;
unsafe import c "SDL3_shadercross/SDL_shadercross.h" as cross;
```

[The test](tests/source/main.tempra) compiles shaders to all of the forms.

## What it can do

| From | To | For |
|---|---|---|
| HLSL, SPIR-V | SPIR-V | Vulkan |
| HLSL, SPIR-V | DXIL | Direct3D 12 |
| HLSL, SPIR-V | MSL | Metal |
| SPIR-V | HLSL | reading it, or other tools |
| HLSL, SPIR-V | DXBC | Direct3D 12 with old drivers |

All of it works on Linux, Windows, macOS, Android and in browsers. Only DXBC is an exception: the compiler for it is a
closed part of Windows, `d3dcompiler_47.dll`. On Windows it is there. On other systems SDL_shadercross looks for
vkd3d, and without it the functions for DXBC say that they cannot do it. SDL needs DXBC only where DXIL is not
supported.

DXIL is signed, as Windows wants it, without `dxil.dll`.

## It is large

The package is compiled already. With `--sources`, there is more to wait for: DXC is a version of LLVM and Clang, and
together with the rest there are almost 900 files to compile. The first build of a program then takes 5 to 15 minutes on most computers, and longer on old ones. Later builds use what is there.
Optimized, a program with it is about 35 MB larger.

A program that is ready for others does not need to carry it. It can compile its shaders ahead, in a tool with this
package, and load the results. For that, SPIR-V, DXIL and MSL are enough.

## Where the files are from

| Folder | From | License |
|---|---|---|
| `src`, `include` | SDL_shadercross, 45ffcfb from 2026-12-18 | zlib |
| `external/DirectXShaderCompiler` | [SDL's version of DXC](https://github.com/libsdl-org/DirectXShaderCompiler), 2c84a1c5 from 2026-06-26 | LLVM, MIT |
| `external/SPIRV-Cross` | [SPIRV-Cross](https://github.com/KhronosGroup/SPIRV-Cross), f11ba9f from 2026-09-16 | Apache or MIT |
| `external/SPIRV-Tools` | [SPIRV-Tools](https://github.com/KhronosGroup/SPIRV-Tools), ef96ed7 from 2026-09-10 | Apache |
| `external/SPIRV-Headers` | [SPIRV-Headers](https://github.com/KhronosGroup/SPIRV-Headers), 04fd3ca from 2026-09-09 | MIT |

SDL_shadercross has no numbered versions yet. Nothing in these folders was changed. Only the files that are needed were
copied: tests, tools, and the parts of DXC for editors and for debugging were left out.

- `generated` has the files that the build of DXC and SPIRV-Tools makes with their own tools.
- `settings/dxc` was written for this package, and says what the systems have.
- `settings/dxcWindows` stands in for the few parts of ATL and the DIA SDK that DXC uses on Windows. They come only
  with Visual Studio.
- `settings/missing.cpp` answers for the parts of DXC that were left out.
