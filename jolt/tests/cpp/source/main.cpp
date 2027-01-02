// Lets a ball fall onto the ground, with classes that are built on those of Jolt.
#include <Jolt/Jolt.h>

#include <Jolt/Core/Factory.h>
#include <Jolt/Core/JobSystemThreadPool.h>
#include <Jolt/Core/TempAllocator.h>
#include <Jolt/Physics/Body/BodyCreationSettings.h>
#include <Jolt/Physics/Collision/BroadPhase/BroadPhaseLayerInterfaceTable.h>
#include <Jolt/Physics/Collision/BroadPhase/ObjectVsBroadPhaseLayerFilterTable.h>
#include <Jolt/Physics/Collision/ObjectLayerPairFilterTable.h>
#include <Jolt/Physics/Collision/Shape/BoxShape.h>
#include <Jolt/Physics/Collision/Shape/SphereShape.h>
#include <Jolt/Physics/PhysicsSystem.h>
#include <Jolt/RegisterTypes.h>
#include <Jolt/Renderer/DebugRendererSimple.h>

#include <atomic>
#include <cstdio>

namespace
{

constexpr JPH::ObjectLayer Ground = 0;
constexpr JPH::ObjectLayer Moving = 1;

class Listener final : public JPH::ContactListener
{
public:
    std::atomic<int> touches = 0;

    void OnContactAdded(const JPH::Body&, const JPH::Body&, const JPH::ContactManifold&, JPH::ContactSettings&) override
    {
        ++touches;
    }
};

class Renderer final : public JPH::DebugRendererSimple
{
public:
    int lines = 0;

    void DrawLine(JPH::RVec3Arg, JPH::RVec3Arg, JPH::ColorArg) override
    {
        ++lines;
    }

    void DrawText3D(JPH::RVec3Arg, const JPH::string_view&, JPH::ColorArg, float) override
    {
    }
};

int fail(const char* what)
{
    std::printf("problem: %s\n", what);
    return 1;
}

int fall()
{
    JPH::ObjectLayerPairFilterTable pairs(2);
    pairs.EnableCollision(Ground, Moving);
    JPH::BroadPhaseLayerInterfaceTable layers(2, 2);
    layers.MapObjectToBroadPhaseLayer(Ground, JPH::BroadPhaseLayer(0));
    layers.MapObjectToBroadPhaseLayer(Moving, JPH::BroadPhaseLayer(1));
    JPH::ObjectVsBroadPhaseLayerFilterTable layerPairs(layers, 2, pairs, 2);
    JPH::PhysicsSystem world;
    world.Init(64, 0, 64, 64, layers, layerPairs, pairs);
    Listener listener;
    world.SetContactListener(&listener);

    JPH::BodyInterface& bodies = world.GetBodyInterface();
    const JPH::BodyCreationSettings floor(new JPH::BoxShape(JPH::Vec3(50, 1, 50)), JPH::RVec3(0, -1, 0), JPH::Quat::sIdentity(),
        JPH::EMotionType::Static, Ground);
    bodies.CreateAndAddBody(floor, JPH::EActivation::DontActivate);
    const JPH::BodyCreationSettings round(
        new JPH::SphereShape(0.5f), JPH::RVec3(0, 3, 0), JPH::Quat::sIdentity(), JPH::EMotionType::Dynamic, Moving);
    const JPH::BodyID ball = bodies.CreateAndAddBody(round, JPH::EActivation::Activate);

    JPH::TempAllocatorImpl memory(8 * 1024 * 1024);
    JPH::JobSystemThreadPool jobs(JPH::cMaxPhysicsJobs, JPH::cMaxPhysicsBarriers, 2);
    for (int i = 0; i < 300 && bodies.IsActive(ball); ++i)
    {
        world.Update(1.0f / 60.0f, 1, &memory, &jobs);
    }
    const float at = float(bodies.GetPosition(ball).GetY());
    if (bodies.IsActive(ball) || at < 0.45f || at > 0.55f)
    {
        return fail("the ball does not lie on the ground");
    }
    if (listener.touches == 0)
    {
        return fail("no contacts");
    }
    Renderer renderer;
    JPH::BodyManager::DrawSettings drawing;
    drawing.mDrawShapeWireframe = true;
    world.DrawBodies(drawing, &renderer);
    return renderer.lines > 0 ? 0 : fail("drawing the bodies");
}

} // namespace

int main()
{
    JPH::RegisterDefaultAllocator();
    JPH::Factory::sInstance = new JPH::Factory();
    JPH::RegisterTypes(); // Stops the program if it was compiled with other settings than the library.
    const int result = fall();
    JPH::UnregisterTypes();
    delete JPH::Factory::sInstance;
    JPH::Factory::sInstance = nullptr;
    if (result == 0)
    {
        std::puts("everything works");
    }
    return result;
}
