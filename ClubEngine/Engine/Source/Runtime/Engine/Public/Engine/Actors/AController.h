#pragma once

#include <Engine/Actors/AActor.h>
#include <Engine/Actors/APawn.h>

namespace CE
{

class AController : public AActor
{
    GENERATED_BODY(AController, AActor)

public:
    AController() = default;

    void Possess(APawn* newPawn);
    void Unpossess();
    APawn* GetPawn() const;

    void SetControlRotation(const FRotator& rotation);
    FRotator GetControlRotation() const;

protected:
    virtual void OnPossess(APawn* newPawn);
    virtual void OnUnpossess(APawn* oldPawn);

    void OnDestroyed() override;

private:
    friend class APawn;

    void UnpossessInternal(APawn* p);

    TObjectHandle<APawn>    pawn;
    FRotator                controlRotation;
};

}
