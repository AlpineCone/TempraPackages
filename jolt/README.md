# Jolt Physics

Jolt 5.7.0 from https://github.com/jrouwe/JoltPhysics, physics for games in three dimensions, with characters, vehicles,
ragdolls and soft bodies. Its license is in `LICENSE.txt`. Tempra builds it from `project.tempra`. Nothing has to be
installed.

Jolt is written in C++. Programs in Tempra use it through [joltc](https://github.com/amerkoleci/joltc), which has the
same as functions of C and is a part of this package:

```tempra
unsafe import c "joltc.h" as jolt;
```

[The test](tests/source/main.tempra) shows how to set up a world, and has contacts, a ray and drawing in it. Three things
to know:

- **Functions that Jolt calls**, as for contacts, go into a struct such as `JPH_ContactListener_Procs`. joltc keeps its
  address, so make it a global variable. Jolt calls them from several threads at once.
- **Shapes** count who uses them. After a body has its shape, `JPH_Shape_Destroy` gives up the share of the program.
- **Browsers** have no threads here. Jolt knows that, and does all work in the calling one.

Programs in C++ can include Jolt's own headers, such as `<Jolt/Jolt.h>`, and build classes on those of Jolt.
[Another test](tests/cpp/source/main.cpp) does that.

It works on Linux, Windows, macOS, Android and in browsers.

## Settings

These macros go into `definitions` of the program, and the library and the headers follow them:

| Macro | What it does |
|---|---|
| `JPH_DOUBLE_PRECISION` | Places are numbers of 64 bits, for worlds of thousands of kilometers. `JPH_RVec3` then has `float64` in it. [A test](tests/doublePrecision/source/main.tempra) uses it |
| `JPH_CROSS_PLATFORM_DETERMINISTIC` | The same results on all systems and processors, a little slower |
| `JPH_ENABLE_ASSERTS` | Checks what the program does with Jolt |
| `JPH_PROFILE_ENABLED` | Measures where the time goes |
| `JPH_OBJECT_STREAM` | Writes and reads objects as text, in C++ |

The library that is compiled already has none of them, so they need the source files. `tempra add jolt` gets them if the
macro is there already, and `tempra update jolt --sources` does it later. Without them, the build says so.

On x64, Jolt calculates with SSE2, so that it runs on every processor. It can use AVX2, but decides that while it is
compiled: with the source files and `cpu = "x86-64-v3"` in an `Output` of the project, it does. Programs in C++ that set
`cpu` need the source files in any case, because Jolt's headers look at it too.

## Where the files are from

| Folder | From | License |
|---|---|---|
| `JoltPhysics` | [Jolt Physics](https://github.com/jrouwe/JoltPhysics) 5.7.0 | MIT |
| `joltc` | [joltc](https://github.com/amerkoleci/joltc), add2fad from 2026-11-27 | MIT |
| `web/include` | [Emscripten](https://github.com/emscripten-core/emscripten) 6.0.4, the instructions of SSE for WebAssembly | MIT |

Nothing in them was changed, except that `web/include/immintrin.h` was written for this package. Samples, tests and tools
were left out, and the parts of Jolt that calculate hair on a graphics card with Direct3D, Vulkan or Metal.
