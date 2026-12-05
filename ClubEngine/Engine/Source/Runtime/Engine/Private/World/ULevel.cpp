#include <Engine/World/ULevel.h>
#include <Engine/World/UWorld.h>

namespace CE
{

IMPLEMENT_CLASS(ULevel)

TSubclassOf<AGameModeBase> ULevel::GetGameModeClass()   const { return gameModeClass;   }
UWorld* ULevel::GetWorld()                              const { return world;           }
bool ULevel::IsAlive(UObjectHandle handle)              const { return actorRegistry.IsAlive(handle) || componentRegistry.IsAlive(handle); }


ULevel::ULevel(UWorld* inWorld)
{
    world = inWorld;
}

void ULevel::TickLevel(const float dt)
{
    actorRegistry.ForEach([dt](UObject& object)
    {
        AActor& actor = static_cast<AActor&>(object);
        actor.Tick(dt);
    });
    componentRegistry.ForEach([dt](UObject& object)
    {
        UActorComponent& component = static_cast<UActorComponent&>(object);
        if (component.GetOwner())
            component.Tick(dt);
    });
}

}