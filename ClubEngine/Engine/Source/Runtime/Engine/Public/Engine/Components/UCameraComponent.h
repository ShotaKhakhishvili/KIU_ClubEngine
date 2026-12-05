#pragma once

#include <Engine/Components/USceneComponent.h>
#include <Engine/EngineTypes.h>

namespace CE
{

class UCameraComponent : public USceneComponent
{
    GENERATED_BODY(UCameraComponent, USceneComponent)

public:
    UCameraComponent() = default;

    FMinimalViewInfo GetCameraView() const;

    bool GetUsePawnControlRotation() const;
    void SetUsePawnControlRotation(bool value);

private:
    float fov = 90.0f;
    float zNear = 0.1f;
    float zFar = 10000.0f;

    bool usePawnControlRotation = false;
};

}
