#pragma once

#include <Core/Types/AudioTypes.h>

#include <CoreUObject/UObject.h>

#include <AudioCore/AudioHandle.h>
#include <AudioCore/ESoundLoadMode.h>

#include <filesystem>

namespace CE
{

class USound final : public UObject
{
    GENERATED_BODY(USound, UObject)

public:
    USound() = default;
    ~USound() override;

    bool                            BuildFromSourceFile (const std::filesystem::path& path, Audio::ESoundLoadMode mode);

    bool                            IsReady             () const noexcept;

    Audio::SoundHandle              GetHandle           () const noexcept;
    const Audio::FSoundDesc&        GetDesc             () const noexcept;

    const std::filesystem::path&    GetSourcePath       () const noexcept;
    Audio::ESoundLoadMode           GetLoadMode         () const noexcept;
    bool                            IsStreamed          () const noexcept;

    uint32                          GetChannels         () const noexcept;
    uint32                          GetSampleRate       () const noexcept;
    uint64                          GetFrameCount       () const noexcept;
    float                           GetDuration         () const noexcept;
    bool                            IsMono              () const noexcept;
    bool                            IsStereo            () const noexcept;

    uint64                          GetMemorySize       () const noexcept;

private:
    void                            Release             ();

    Audio::FSoundDesc               desc;
    Audio::SoundHandle              handle;

    std::filesystem::path           sourcePath;
    Audio::ESoundLoadMode           loadMode = Audio::ESoundLoadMode::Decoded;
};

}