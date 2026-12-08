#pragma once

#include <CoreUObject/UObject.h>
#include <CoreUObject/TObjectHandle.h>
#include <CoreUObject/UObjectRegistry.h>
#include <CoreUObject/TSubclassOf.h>

#include <Audio/Scene/FAudioScene.h>

#include <Renderer/Scene/FScene.h>

#include <Engine/Actors/AActor.h>
#include <Engine/Components/UActorComponent.h>
#include <Engine/World/FActorSpawnParameters.h>
#include <Engine/Input/Types/FInputState.h>
#include <Engine/Actors/AGameModeBase.h>
#include <Engine/Actors/APlayerController.h>

#include <vector>
#include <type_traits>

namespace CE
{

class WorldSystem;

class UWorld : public UObject
{
    GENERATED_BODY(UWorld, UObject)

public:
    ~UWorld();

    AActor* SpawnActor(const UClass* actorClass, const FTransform& transform, const FActorSpawnParameters& params = {});

    template<typename T>
        requires std::is_base_of_v<AActor, T>
    T* SpawnActor(const FTransform& transform, const FActorSpawnParameters& params = {});

    template<typename T>
        requires std::is_base_of_v<AActor, T>
    T* SpawnActor(TSubclassOf<T> actorClass, const FTransform& transform, const FActorSpawnParameters& params = {});

    template<typename T>
        requires std::is_base_of_v<AActor, T>
    T* SpawnActorDeferred(const FTransform& transform);

    template<typename T>
        requires std::is_base_of_v<AActor, T>
    T* SpawnActorDeferred(TSubclassOf<T> actorClass, const FTransform& transform);

    void Destroy(AActor* actor);

    template<typename T>
        requires std::is_base_of_v<UActorComponent, T>
    void DestroyComponent(T* component);

    template<typename T>
        requires std::is_base_of_v<AActor, T>
    T* ResolveActor(TObjectHandle<T> handle) const;

    template<typename T>
        requires std::is_base_of_v<UActorComponent, T>
    T* ResolveComponent(TObjectHandle<T> handle) const;

    template<typename T>
        requires std::is_base_of_v<AActor, T>
    void GetAllActorsOfClass(TArray<T*>& outActors);

    template<typename T>
    T* GetActorOfClass();

    FScene& GetScene();
    FAudioScene& GetAudioScene();

    void SetPersistentLevel(TSubclassOf<ULevel> levelClass);

    bool HasBegunPlay() const;

    AGameModeBase* GetGameMode() const;

    const TArray<TObjectHandle<APlayerController>>& GetPlayerControllers() const;
    APlayerController* GetFirstPlayerController() const;

private:
    friend class WorldSystem;
    friend class Application;

    void BeginPlay();
    void EndPlay();

    ULevel* GetLevelFromRegistryID(uint32 registryId) const;

    void TickWorld(float dt, const FInputState& inputState);

    ULevel*                                     persistentLevel = new ULevel(this);
    TArray<ULevel*>                             streamedLevels;

    FScene                                      scene;
    FAudioScene                                 audioScene;

    TObjectHandle<AGameModeBase>                gameMode{};
    TArray<TObjectHandle<APlayerController>>    playerControllers;

    bool                                        begunPlay = false;
};

}

#include "UWorld.inl"

