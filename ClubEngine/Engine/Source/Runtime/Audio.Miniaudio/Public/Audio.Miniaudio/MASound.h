#pragma once

#include <Core/Types/AudioTypes.h>
#include <Core/Containers/TArray.h>

#include <filesystem>

namespace CE::Audio
{

class MASound
{
public:
    MASound(const FSoundDesc& desc, const void* pcmData);
    MASound(const FSoundDesc& desc, std::filesystem::path path);

    const FSoundDesc& GetDesc() const;
    const void* GetData() const;
    const std::filesystem::path& GetPath() const;
    bool IsStreaming() const;

private:
    FSoundDesc              desc;
    TArray<uint8>           pcm;
    std::filesystem::path   path;
    bool                    streaming = false;

};

}