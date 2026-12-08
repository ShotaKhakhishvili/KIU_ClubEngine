#include <Engine/World/UWorld.h>

#include <algorithm>

namespace CE
{

IMPLEMENT_CLASS(UWorld)

bool UWorld::HasBegunPlay()                                                     const   { return begunPlay;                     }
AGameModeBase* UWorld::GetGameMode()                                            const   { return ResolveActor(gameMode);        }
const TArray<TObjectHandle<APlayerController>>& UWorld::GetPlayerControllers()  const   { return playerControllers;             }
FScene& UWorld::GetScene()                                                              { return scene;                         }
FAudioScene& UWorld::GetAudioScene()                                                    { return audioScene;                    }

AActor* UWorld::SpawnActor(const UClass* actorClass, const FTransform& transform, const FActorSpawnParameters& params)
{
    if (FObjectInitializer::GetCurrent() != nullptr)
    {
        CE_LOG(Error, "Can't spawn {} inside an actor constructor.", actorClass ? actorClass->GetName() : "null");
        return nullptr;
    }

    if (actorClass == nullptr || !actorClass->IsChildOf(AActor::StaticClass()))
    {
        CE_LOG(Error, "Tried To Spawn Non-Actor Class {}.", actorClass ? actorClass->GetName() : "null");
        return nullptr;
    }

    AActor* actor = nullptr;

    {
        FObjectInitializer initializer(persistentLevel);

        const UObjectHandle handle = persistentLevel->actorRegistry.Create(actorClass);

        if (!handle.IsValid())
            return nullptr;

        actor = static_cast<AActor*>(persistentLevel->actorRegistry.Resolve(handle));
    }

    if (params.name != nullptr)
        actor->SetName(params.name);

    if (!actor->rootComponent)
        actor->rootComponent = actor->CreateComponentInternal<USceneComponent>("DefaultSceneRoot");

    actor->rootComponent->SetWorldTransform(transform);
    actor->RegisterAllComponents();

    if (!params.deferConstruction)
        actor->FinishSpawning(transform);

    return actor;
}

APlayerController* UWorld::GetFirstPlayerController() const
{
    for (const TObjectHandle<APlayerController>& handle : playerControllers)
    {
        if (APlayerController* playerController = ResolveActor(handle))
            return playerController;
    }
    return nullptr;
}

void UWorld::SetPersistentLevel(const TSubclassOf<ULevel> levelClass)
{
    if (begunPlay)
    {
        CE_LOG(Warning, "Can't change the persistent level after BeginPlay.");
        return;
    }

    if (!levelClass || levelClass->IsAbstract())
    {
        CE_LOG(Error, "Tried to set a null or abstract persistent level class.");
        return;
    }

    ULevel* newLevel = static_cast<ULevel*>(levelClass->Construct().release());
    newLevel->world = this;

    delete persistentLevel;
    persistentLevel = newLevel;
}

void UWorld::BeginPlay()
{
    if (begunPlay)
        return;

    TSubclassOf<AGameModeBase> gameModeClass = persistentLevel->GetGameModeClass();
    if (!gameModeClass)
        gameModeClass = AGameModeBase::StaticClass();

    AGameModeBase* spawnedGameMode = SpawnActor(gameModeClass, FTransform());
    if (!spawnedGameMode)
    {
        CE_LOG(Error, "Failed to spawn game mode {}.", gameModeClass->GetName());
        return;
    }
    gameMode = TObjectHandle<AGameModeBase>(spawnedGameMode->GetHandle());

    if (APlayerController* playerController = spawnedGameMode->Login())
    {
        playerControllers.push_back(TObjectHandle<APlayerController>(playerController->GetHandle()));
        spawnedGameMode->RestartPlayer(playerController);
    }

    begunPlay = true;
    spawnedGameMode->StartPlay();
}

void UWorld::EndPlay()
{
    if (!begunPlay)
        return;

    begunPlay = false;

    TArray<AActor*> actors;
    GetAllActorsOfClass(actors);

    for (AActor* actor : actors)
        actor->DispatchEndPlay(EEndPlayReason::WorldShutdown);
}

void UWorld::TickWorld(const float dt, const FInputState& inputState)
{
    for (const TObjectHandle<APlayerController>& handle : playerControllers)
    {
        if (APlayerController* playerController = ResolveActor(handle))
            playerController->ProcessPlayerInput(dt, inputState);
    }

    persistentLevel->TickLevel(dt);
    for (ULevel* level : streamedLevels)
        level->TickLevel(dt);

    for (const TObjectHandle<APlayerController>& handle : playerControllers)
    {
        if (APlayerController* playerController = ResolveActor(handle))
            playerController->UpdateCamera();
    }

    persistentLevel->componentRegistry.FlushPendingDestroy();
    persistentLevel->actorRegistry.FlushPendingDestroy();
    for (ULevel* level : streamedLevels)
    {
        level->componentRegistry.FlushPendingDestroy();
        level->actorRegistry.FlushPendingDestroy();
    }

    std::erase_if(playerControllers, [this](const TObjectHandle<APlayerController>& handle)
    {
        return ResolveActor(handle) == nullptr;
    });
}

ULevel* UWorld::GetLevelFromRegistryID(uint32 registryId) const
{
    if (persistentLevel->actorRegistry.GetRegistryId() == registryId ||
                persistentLevel->componentRegistry.GetRegistryId() == registryId)
        return persistentLevel;

    auto level = std::ranges::find_if(streamedLevels, [&registryId](ULevel* level)
    {
        return level->actorRegistry.GetRegistryId() == registryId ||
                level->componentRegistry.GetRegistryId() == registryId;
    });

    return level == streamedLevels.end() ?  nullptr : *level;
}

UWorld::~UWorld()
{
    for (const ULevel* level : streamedLevels)
        delete level;

    delete persistentLevel;
}

void UWorld::Destroy(AActor* actor)
{
    if(actor == nullptr)
        return;

    if (actor->IsPendingDestroy())
        return;

    ULevel* level = actor->level;
    level->actorRegistry.Destroy(actor->GetHandle());

    for (const auto& component : actor->ownedComponents)
        level->componentRegistry.Destroy(component->GetHandle());

    actor->DispatchEndPlay(EEndPlayReason::Destroyed);
    actor->OnDestroyed();
    actor->UnregisterAllComponents();

    for (const auto& component : actor->ownedComponents)
        component->OnDestroyed();

    actor->ownedComponents.clear();
    actor->rootComponent = nullptr;
}

}