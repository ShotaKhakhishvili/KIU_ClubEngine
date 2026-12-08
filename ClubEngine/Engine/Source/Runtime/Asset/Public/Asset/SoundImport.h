#pragma once

#include <Asset/USound.h>
#include <CoreUObject/TObjectHandle.h>

namespace CE
{

TObjectHandle<USound> ImportSound(const std::filesystem::path& path, Audio::ESoundLoadMode mode = Audio::ESoundLoadMode::Decoded);

}
