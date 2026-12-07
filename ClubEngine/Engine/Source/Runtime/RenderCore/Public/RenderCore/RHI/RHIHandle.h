#pragma once

#include <Core/Types/THandle.h>

namespace CE::RHI
{
    template<typename T>
    using RHIHandle = THandle<T>;

    class RHIShaderTag{};
    class RHITextureTag{};
    class RHIBufferTag{};
    class RHIVertexArrayTag{};
	class RHIRenderTargetTag{};
	class RHISyncFenceTag{};

    using ShaderHandle              = RHIHandle<RHIShaderTag>;
    using TextureHandle             = RHIHandle<RHITextureTag>;
    using BufferHandle              = RHIHandle<RHIBufferTag>;
    using VertexArrayHandle         = RHIHandle<RHIVertexArrayTag>;
	using RenderTargetHandle        = RHIHandle<RHIRenderTargetTag>;
	using SyncFenceHandle           = RHIHandle<RHISyncFenceTag>;
}