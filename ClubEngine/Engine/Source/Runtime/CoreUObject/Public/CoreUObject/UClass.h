#pragma once

#include <memory>
#include <type_traits>
#include <string_view>
#include <Core/Containers/TArray.h>
#include <Core/Types/CoreTypes.h>

namespace CE
{

class UObject;
class UObjectRegistry;

using FClassConstructor = std::unique_ptr<UObject> (*)();

class UClass
{
public:
    UClass(const char* name, UClass* superClass, FClassConstructor constructor);

    UClass(const UClass&) = delete;
    UClass& operator=(const UClass&) = delete;
    UClass(UClass&&) = delete;
    UClass& operator=(UClass&&) = delete;

    const char* GetName() const noexcept;
    UClass* GetSuperClass() const noexcept;

    bool IsChildOf(const UClass* other) const noexcept;
    bool IsAbstract() const noexcept;

    static UClass* FindClass(std::string_view);
    uint32 GetClassID() const;

    static const TArray<UClass*>& GetAllClasses();

private:
    friend class UObjectRegistry;

    static uint32 globalClassID;
    uint32 classID;

    std::unique_ptr<UObject> Construct() const;

    const char* name;
    UClass* superClass;
    FClassConstructor constructor;
};

template<typename T>
constexpr FClassConstructor GetClassConstructor()
{
    if constexpr (std::is_abstract_v<T> || !std::is_default_constructible_v<T>)
        return nullptr;
    else
        return []() -> std::unique_ptr<UObject> { return std::make_unique<T>(); };
}

}