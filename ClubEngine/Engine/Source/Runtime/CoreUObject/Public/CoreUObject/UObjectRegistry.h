#pragma once

#include <Core/Types/CoreTypes.h>
#include <Core/Containers/TPool.h>

#include <CoreUObject/UObject.h>
#include <CoreUObject/UObjectHandle.h>
#include <CoreUObject/TObjectHandle.h>

#include <vector>
#include <memory>

namespace CE
{

class UObjectRegistry
{
public:

    UObjectRegistry();

    UObject* Resolve(UObjectHandle handle);
    void Destroy(UObjectHandle handle);

    template<typename T, typename... Args>
    TObjectHandle<T> Create(Args&&... args);

    UObjectHandle Create(const UClass* objectClass);

    template<typename T>
    T* Resolve(TObjectHandle<T> handle);

    template<typename F>
    void ForEach(F&& fn);

    uint32 GetRegistryId() const;

    bool IsAlive(UObjectHandle handle) const;

    void FlushPendingDestroy();
    void DestroyRegistry();

    template<typename F>
    void ForEachOfClass(const UClass* objectClass, F&& fn);

    template<typename T>
    void GetAllObjectsOfClass(const UClass* objectClass, TArray<T*>& outObjects);

private:
    struct Slot
    {
        std::unique_ptr<UObject> object;
        uint32 generation = 0;
        bool alive = false;
        TPoolHandle<UObjectHandle> classPoolEntry;
    };

    UObjectHandle Emplace(std::unique_ptr<UObject> object);

    UObject* ResolveRaw(UObjectHandle handle);
    Slot* GetSlotFromHandle(UObjectHandle handle);

    template<typename F>
    bool ForEachOfExactClass(const UClass* objectClass, F&& fn);

    TArray<uint32>                  pendingDestroy;

    TArray<uint32>                  freeList;
    TArray<Slot>                    slots;
    TArray<TPool<UObjectHandle>>    objectPoolsByClass;
    uint64                          nextID = 0;

    static uint32                   registryCounter;
    uint32                          registryId;
};

}

#include "UObjectRegistry.inl"