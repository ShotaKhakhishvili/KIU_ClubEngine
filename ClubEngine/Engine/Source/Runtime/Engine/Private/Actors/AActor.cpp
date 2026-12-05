#include <Engine/Actors/AActor.h>
#include <Engine/Components/UCameraComponent.h>
#include <Engine/World/UWorld.h>

namespace CE
{

IMPLEMENT_CLASS(AActor)

USceneComponent* AActor::GetRootComponent() const { return rootComponent;                       }
FTransform AActor::GetActorTransform()      const { return rootComponent->GetWorldTransform();  }
FVector AActor::GetActorLocation()          const { return rootComponent->GetWorldLocation();   }
FRotator AActor::GetActorRotation()         const { return rootComponent->GetWorldRotation();   }
FVector AActor::GetActorScale()             const { return rootComponent->GetWorldScale();      }

bool AActor::HasBegunPlay()                 const { return state == EActorState::Playing;   }

void AActor::FinishSpawning(const FTransform& transform)
{
    if (state != EActorState::Constructed || IsPendingDestroy())
        return;

    state = EActorState::Spawned;
    rootComponent->SetWorldTransform(transform);

    OnSpawned();
    if (GetWorld() && GetWorld()->HasBegunPlay())
        DispatchBeginPlay();
}
void AActor::Tick(const float dt)
{
    (void)dt;
}

void AActor::RegisterAllComponents()
{
    for (UActorComponent* component : ownedComponents)
        component->RegisterComponent();
}

void AActor::UnregisterAllComponents()
{
    for (UActorComponent* component : ownedComponents)
        component->UnregisterComponent();
}

UWorld* AActor::GetWorld() const
{
    return level ? level->GetWorld() : nullptr;
}

ULevel* AActor::GetLevel() const
{
    return level;
}

bool AActor::IsPendingDestroy() const
{
    return level && !level->IsAlive(GetHandle());
}

void AActor::CalcCamera(FMinimalViewInfo& outView) const
{
    for (const UActorComponent* component : ownedComponents)
    {
        if (const auto* c = dynamic_cast<const UCameraComponent*>(component))
        {
            outView = c->GetCameraView();
            return;
        }
    }

    outView = {};
    if (rootComponent)
    {
        outView.pos = rootComponent->GetWorldLocation();
        outView.rot = rootComponent->GetWorldRotationInQuat();
    }
}

void AActor::OnSpawned()
{
}

void AActor::OnDestroyed()
{
}

void AActor::BeginPlay()
{
}

void AActor::EndPlay(EEndPlayReason reason)
{
}

void AActor::DispatchBeginPlay()
{
    if (state != EActorState::Spawned)
        return;

    state = EActorState::Playing;
    BeginPlay();

    for (UActorComponent* component : ownedComponents)
        component->BeginPlay();
}

void AActor::DispatchEndPlay(const EEndPlayReason reason)
{
    if (state != EActorState::Playing)
        return;

    state = EActorState::EndedPlay;
    for (UActorComponent* c : ownedComponents)
        c->EndPlay(reason);

    EndPlay(reason);
}

}