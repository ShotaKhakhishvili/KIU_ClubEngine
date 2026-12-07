#include <AudioCore/Audio.h>

#include <cassert>
#include <memory>

namespace CE::Audio
{

namespace
{

std::unique_ptr<IAudioDevice> device;

}

IAudioDevice& Get()
{
    assert(device);
    return *device;
}

void Set(std::unique_ptr<IAudioDevice> newDevice)
{
    device = std::move(newDevice);
}

}