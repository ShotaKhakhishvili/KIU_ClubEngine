#include <Engine/Systems/WorldSystem.h>
#include <Engine/Systems/InputSystem.h>

namespace CE
{

WorldSystem::WorldSystem(InputSystem* inputSystem)
    : inputSystem(inputSystem)
{
}

const char* WorldSystem::GetName() const noexcept
{
    return "WorldSystem"; 
}

bool WorldSystem::Init()
{
    CE_LOG(Info, "World was initialized");

    return true;
}

int WorldSystem::Update(const float dt)
{
    world.TickWorld(dt, inputSystem->GetInputState());

    return 0;
}

const UWorld& WorldSystem::GetWorld() const
{
    return world;
}   

UWorld& WorldSystem::GetWorld()
{
    return world;
}   

}