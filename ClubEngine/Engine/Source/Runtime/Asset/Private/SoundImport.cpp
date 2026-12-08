#include <Core/ClubCore.h>

#include <Asset/SoundImport.h>

#include <CoreUObject/AssetRegistry.h>

#include <cctype>

namespace CE
{

TObjectHandle<USound> ImportSound(const std::filesystem::path& path, const Audio::ESoundLoadMode mode)
{
    std::string extension = path.extension().string();

    for (char& c : extension)
        c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));

    if (extension != ".wav" && extension != ".mp3" && extension != ".flac")
    {
        CE_LOG(Error, "Unsupported Sound Format [{}]: {}", extension, path.string());
        return {};
    }

    AssetRegistry& assets = GetAssetRegistry();

    if (const TObjectHandle<USound> cached = assets.FindByPath<USound>(path); cached.IsValid())
        return cached;

    const TObjectHandle<USound> handle = assets.Create<USound>();
    USound* sound = assets.Resolve(handle);

    if (sound == nullptr || !sound->BuildFromSourceFile(path, mode))
        return {};

    assets.RegisterPath(path, handle.GetRaw());
    return handle;
}

}
