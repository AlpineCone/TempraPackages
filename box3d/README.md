# Box3D

Box3D 0.1.0 from https://github.com/erincatto/box3d, physics for games in three dimensions, by the author of Box2D. It is
the first version, so its functions may still change. Its license is in `LICENSE.txt`. Tempra builds it from `project.tempra`. Nothing has to be installed.

```tempra
import std.console;
unsafe import c "box3d/box3d.h" as box3d;

void main()
{
    var settings = box3d.b3DefaultWorldDef();
    settings.gravity = box3d.b3Vec3 { x = 0.0, y = -10.0, z = 0.0 };
    val world = box3d.b3CreateWorld(&settings);
    defer box3d.b3DestroyWorld(world);

    var place = box3d.b3DefaultBodyDef();
    place.type = box3d.b3_dynamicBody;
    place.position = box3d.b3Vec3 { x = 0.0, y = 4.0, z = 0.0 };
    val body = box3d.b3CreateBody(world, &place);
    val shape = box3d.b3DefaultShapeDef();
    val box = box3d.b3MakeBoxHull(0.5, 0.5, 0.5);
    _ = box3d.b3CreateHullShape(body, &shape, &box.base);

    for (_ in 0..60)
    {
        box3d.b3World_Step(world, 1.0 / 60.0, 4);
    }
    console.printLine("{box3d.b3Body_GetPosition(body).y}");
}
```

[The test](tests/source/main.tempra) stacks boxes, swings a pendulum, casts a ray, and lets threads work together.

It works on Linux, Windows, macOS, Android and in browsers. It calculates with SSE2, NEON or the vectors of WebAssembly.

- **Threads:** `workerCount` in `b3WorldDef` says how many to use, and Box3D starts them itself. The results stay the same, down to the last bit. Browsers have no threads here, so leave it at 1 there.
- **Addresses in definitions** are only read during the call. `&definition` of a local variable is fine.

## Large worlds

With `BOX3D_DOUBLE_PRECISION`, places are numbers of 64 bits, so that a world can be thousands of kilometers wide. `b3Pos`
then has `float64` in it. Put the macro into the project of the program, and both the library and the headers follow it:

```tempra
Project project = Project
{
    name = "game",
    packages = [Package { name = "box3d", path = "libraries/box3d" }],
    definitions = ["BOX3D_DOUBLE_PRECISION"],
};
```

The library that is compiled already has numbers of 32 bits, so this needs the source files. `tempra add box3d` gets them if
the macro is there already, and `tempra update box3d --sources` does it later. Without them, the build says so.
[A test](tests/doublePrecision/source/main.tempra) lets a box fall 10,000 km away from the middle.

Other macros that need the source files: `BOX3D_DISABLE_SIMD`, and `B3_ENABLE_ASSERT`, which checks what the program hands over.

## Where the files are from

`src` and `include` are from version 0.1.0 of Box3D. Nothing in them was changed. Its samples, tests and tools were left out.

`web` has two headers of [Emscripten](https://github.com/emscripten-core/emscripten) 6.0.4 with the instructions of SSE2 for WebAssembly, under the MIT license.
`windows/Windows.h` was written for this package, because the compiler has that file with a small letter.
