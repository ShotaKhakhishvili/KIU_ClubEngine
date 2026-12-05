#pragma once

#include <Engine/ISystem.h>
#include <Engine/World/UWorld.h>

namespace CE
{

class InputSystem;

class WorldSystem : public ISystem
{
public:
    explicit WorldSystem(InputSystem* inInputSystem);

    const char*         GetName     ()              const       noexcept        override;
    bool                Init        ()                                          override;
    int                 Update      (float dt)                                  override;

    const UWorld&       GetWorld    ()              const                               ;
    UWorld&             GetWorld    ()                                                  ;

private:
    UWorld              world;
    InputSystem*        inputSystem;
};

}