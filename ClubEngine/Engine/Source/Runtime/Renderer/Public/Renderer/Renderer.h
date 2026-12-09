#pragma once

#include <Core/Types/RHITypes.h>

#include <Asset/UStaticMesh.h>

#include <Renderer/Scene/LightTypes.h>
#include <Renderer/Scene/FSceneViewFamily.h>
#include <Renderer/FFrameData.h>

namespace CE
{
struct FPrimitiveSceneProxy;

class FScene;
class Renderer
{
public:
    explicit Renderer(RHI::Backend backend);
    ~Renderer();

    void Render(const FSceneViewFamily& sceneViewFamily);
    static void Present(const FRenderTarget& renderTarget, const RHI::ViewportDesc& viewDesc);

    void SetBackend(RHI::Backend backend);

private:
    struct FTranslucentDraw
    {
        const UStaticMesh* mesh;
        const FSubMesh*    subMesh;
        UMaterial*         material;
        FMatrix4x4F        localToWorld;
        float              distSq;
    };

    TArray<FTranslucentDraw> translucentDraws;

    void HandlePrimitiveDraw(const FVectorF& viewOrigin, const FPrimitiveSceneProxy& proxy);
    UMaterial* ResolveSubMeshMaterial(const UStaticMesh& staticMesh, const FSubMesh& subMesh,
                                      const TArray<TObjectHandle<UMaterial>>& overrides) const;
    void DrawSubMesh(const UStaticMesh& staticMesh, const FSubMesh& subMesh, UMaterial& material,
                     const FMatrix4x4F& localToWorld, bool forceNoDepthWrite = false) const;


    static void EnsureBufferCapacity(RHI::BufferHandle& handle, uint32& capacity, uint32 required, uint32 elementSize);
    void UpdateLightSSBOs(const FSceneViewFamily& sceneViewFamily);

    RHI::Backend backend;

    // Frame Data
    RHI::BufferHandle frameDataHandle;
    uint32 frameDataSlot = 0;

    RHI::BufferHandle directionalLightSSBOHandle;
    uint32 directionalLightSlot = 1;
    TArray<FGPUDirectionalLight> directionalLights;
    uint32 directionalLightCountOnBuffer = 16;

    RHI::BufferHandle localLightSSBOHandle;
    uint32 localLightSlot = 2;
    TArray<FGPULocalLight> localLights;
    uint32 localLightCountOnBuffer = 16;
};

}