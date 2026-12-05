#include <CoreUObject/TObjectHandle.h>

#include <Engine/Actors/AController.h>
#include <Engine/World/UWorld.h>

namespace CE
{

IMPLEMENT_CLASS(AController)

APawn* AController::GetPawn()                                   const   { return pawn.IsValid() ? GetWorld()->ResolveActor(pawn) : nullptr;}
FRotator AController::GetControlRotation()                      const   { return controlRotation;       }
TSubclassOf<APawn> AController::GetDefaultPawnClass()           const   { return defaultPawnClass;      }

void AController::SetControlRotation(const FRotator& rotation)          { controlRotation = rotation;   }

void AController::Possess(APawn* newPawn)
{
    if (!newPawn || newPawn->IsPendingDestroy() || IsPendingDestroy() || GetPawn() == newPawn)
        return;

    Unpossess();

    pawn = TObjectHandle<APawn>(newPawn->GetHandle());
    if (AController* previous = newPawn->GetController())
        previous->Unpossess();

    newPawn->controller = TObjectHandle<AController>(GetHandle());

    OnPossess(newPawn);
    newPawn->OnPossessedBy(this);
}

void AController::Unpossess()
{
    UnpossessInternal(GetPawn());
}

void AController::OnPossess(APawn* newPawn)
{
    (void)newPawn;
}

void AController::OnUnpossess(APawn* oldPawn)
{
    (void)oldPawn;
}

void AController::OnDestroyed()
{
    Super::OnDestroyed();

    Unpossess();
}

void AController::UnpossessInternal(APawn* oldPawn)
{
    if (!oldPawn)
        return;

    OnUnpossess(oldPawn);
    oldPawn->OnUnpossessed();

    oldPawn->controller.Invalidate();
    pawn.Invalidate();
}

}