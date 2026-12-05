#pragma once 

#include <CoreUObject/UObject.h>
#include <CoreUObject/UObjectRegistry.h>
#include <CoreUObject/TSubclassOf.h>

#include <Engine/Components/UActorComponent.h>

#include <type_traits>

namespace CE
{

class AGameModeBase;
class UWorld;

class ULevel : public UObject
{
    GENERATED_BODY(ULevel, UObject)

public:
    ULevel() = default;
    explicit ULevel(UWorld* world);

    UWorld* GetWorld() const;

    template<typename T>
        requires std::is_base_of_v<UActorComponent, T>
    T* CreateComponent(AActor* owner);

    template<typename T> 
        requires std::is_base_of_v<UActorComponent, T>
    T* ResolveComponent(TObjectHandle<T> componentHandle);

    template<typename T>
        requires std::is_base_of_v<AActor, T>
    T* ResolveActor(TObjectHandle<T> componentHandle);

    bool IsAlive(UObjectHandle handle) const;

    TSubclassOf<AGameModeBase> GetGameModeClass() const;

protected:
    TSubclassOf<AGameModeBase>      gameModeClass = TSubclassOf<AGameModeBase>();

private:
    friend class UWorld;

    void TickLevel(float dt);

    UWorld*                         world = nullptr;
    UObjectRegistry                 actorRegistry;
    UObjectRegistry                 componentRegistry;
};

}

#include "ULevel.inl"