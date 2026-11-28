#pragma once

#include <type_traits>

namespace CE
{

template<typename T>
        requires std::is_base_of_v<UActorComponent,T>
T* AActor::CreateComponentInternal(const char* name)
{
    T* c = level->CreateComponent<T>(this);
    if (name) c->SetName(name);
    ownedComponents.push_back(c);
    return c;
}

template <typename T>
        requires std::is_base_of_v<UActorComponent,T>
T* AActor::AddComponent(const char* name)
{
    if (state == EActorState::Constructed || IsPendingDestroy())
    {
        CE_LOG(Error, "Illegal AddComponent on {}.", GetName());
        return nullptr;
    }

    T* c = CreateComponentInternal<T>(name);

    if constexpr (std::is_base_of_v<USceneComponent, T>)
        c->SetParentComponent(rootComponent);

    c->RegisterComponent();

    if (HasBegunPlay())
        c->BeginPlay();

    return c;
}

template <typename T>
    requires std::is_base_of_v<UActorComponent,T>
T* AActor::CreateDefaultSubobject(const char* name)
{
    if (FObjectInitializer::GetCurrent() == nullptr)
    {
        CE_LOG(Error, "CreateDefaultSubobject outside construction on {}.", GetName());
        return nullptr;
    }

    return CreateComponentInternal<T>(name);

}

}