# Box2D

Box2D 3.2.0 from https://github.com/erincatto/box2d, physics for games in two dimensions. Its license is in `LICENSE.txt`. Tempra builds it from `project.tempra`. Nothing has to be installed.

```tempra
import std.console;
unsafe import c "box2d/box2d.h" as box2d;

void main()
{
    var settings = box2d.b2DefaultWorldDef();
    settings.gravity = box2d.b2Vec2 { x = 0.0, y = -10.0 };
    val world = box2d.b2CreateWorld(&settings);
    defer box2d.b2DestroyWorld(world);

    var place = box2d.b2DefaultBodyDef();
    place.type = box2d.b2_dynamicBody;
    place.position = box2d.b2Vec2 { x = 0.0, y = 4.0 };
    val body = box2d.b2CreateBody(world, &place);
    val shape = box2d.b2DefaultShapeDef();
    val box = box2d.b2MakeBox(0.5, 0.5);
    _ = box2d.b2CreatePolygonShape(body, &shape, &box);

    for (_ in 0..60)
    {
        box2d.b2World_Step(world, 1.0 / 60.0, 4);
    }
    console.printLine("{box2d.b2Body_GetPosition(body).y}");
}
```

[The test](tests/source/main.tempra) stacks boxes, swings a pendulum, casts a ray, and lets threads work together.

It works on Linux, Windows, macOS, Android and in browsers. It calculates with SSE2, NEON or the vectors of WebAssembly. On x64, it looks for AVX2 when it starts and then uses that.

- **Threads:** `workerCount` in `b2WorldDef` says how many to use, and Box2D starts them itself. The results stay the same, down to the last bit. Browsers have no threads here, so leave it at 1 there.
- **Addresses in definitions** are only read during the call. `&definition` of a local variable is fine.

## Large worlds

With `BOX2D_DOUBLE_PRECISION`, places are numbers of 64 bits, so that a world can be thousands of kilometers wide. `b2Pos`
then has `float64` in it. Put the macro into the project of the program, and both the library and the headers follow it:

```tempra
Project project = Project
{
    name = "game",
    packages = [Package { name = "box2d", path = "libraries/box2d" }],
    definitions = ["BOX2D_DOUBLE_PRECISION"],
};
```

The library that is compiled already has numbers of 32 bits, so this needs the source files. `tempra add box2d` gets them if
the macro is there already, and `tempra update box2d --sources` does it later. Without them, the build says so.
[A test](tests/doublePrecision/source/main.tempra) lets a box fall 10,000 km away from the middle.

Other macros that need the source files: `BOX2D_DISABLE_SIMD`, and `B2_ENABLE_ASSERT`, which checks what the program hands over.

## Where the files are from

`src` and `include` are from version 3.2.0 of Box2D. Nothing in them was changed. Its samples, tests and tools were left out.

`web` has two headers of [Emscripten](https://github.com/emscripten-core/emscripten) 6.0.4 with the instructions of SSE2 for WebAssembly, under the MIT license.
