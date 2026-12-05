#pragma once

#include <CoreUObject/UObject.h>

#include <Engine/Components/USceneComponent.h>
#include <Engine/World/FObjectInitializer.h>
#include <Engine/World/ULevel.h>
#include <Engine/EngineTypes.h>

#include <type_traits>

namespace CE
{

class UWorld;

class AActor : public UObject
{
    GENERATED_BODY(AActor, UObject)

public:
    AActor() = default;
    ~AActor() override = default;

    void FinishSpawning(const FTransform& transform);

    virtual void Tick(float dt);

    void RegisterAllComponents();
    void UnregisterAllComponents();

    USceneComponent* GetRootComponent() const;

    FTransform GetActorTransform() const;
    FVector GetActorLocation() const;
    FRotator GetActorRotation() const;
    FVector GetActorScale() const;

    UWorld* GetWorld() const;
    ULevel* GetLevel() const;

    bool IsPendingDestroy() const;

    virtual void CalcCamera(FMinimalViewInfo& outView) const;

protected:
    virtual void OnSpawned();
    virtual void OnDestroyed();

    virtual void BeginPlay();
    virtual void EndPlay(EEndPlayReason reason);

    template<typename T>
        requires std::is_base_of_v<UActorComponent,T>
    T* AddComponent(const char* name);

    template<typename T>
        requires std::is_base_of_v<UActorComponent,T>
    T* CreateDefaultSubobject(const char* name);

    USceneComponent* rootComponent = nullptr;

    bool HasBegunPlay() const;

private:
    friend class UWorld;
    friend class AGameModeBase;

    template<typename T>
        requires std::is_base_of_v<UActorComponent,T>
    T* CreateComponentInternal(const char* name);

    void DispatchBeginPlay();
    void DispatchEndPlay(EEndPlayReason reason);

    TArray<UActorComponent*>    ownedComponents;
    ULevel*                     level = FObjectInitializer::GetCurrent();
    EActorState                 state = EActorState::Constructed;
};

}

#include "AActor.inl"