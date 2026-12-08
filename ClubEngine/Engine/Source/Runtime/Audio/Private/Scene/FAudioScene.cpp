#include <Audio/Scene/FAudioScene.h>

#include <AudioCore/Audio.h>

namespace CE
{

FAudioSourceProxyHandle FAudioScene::AddSource(const FAudioSourceProxy& newProxy)
{
    const FAudioSourceProxyHandle handle = sourceProxyPool.Add(newProxy);

    if (FAudioSourceProxy* proxy = sourceProxyPool.Resolve(handle))
        proxy->selfHandle = handle;

    return handle;
}

bool FAudioScene::RemoveSource(const FAudioSourceProxyHandle& proxyToRemove)
{
    if (FAudioSourceProxy* proxy = sourceProxyPool.Resolve(proxyToRemove); proxy && proxy->voiceHandle.IsValid())
        Audio::Get().DestroyVoice(proxy->voiceHandle);

    return sourceProxyPool.Remove(proxyToRemove);
}

bool FAudioScene::UpdateSourceTransform(const FAudioSourceProxyHandle handle, const FTransform& transform)
{
    FAudioSourceProxy* proxy = sourceProxyPool.Resolve(handle);

    if(proxy == nullptr)
        return false;

    proxy->localToWorld = transform;
    return true;
}

bool FAudioScene::UpdateSourceSound(FAudioSourceProxyHandle handle, TObjectHandle<USound> sound)
{
    FAudioSourceProxy* proxy = sourceProxyPool.Resolve(handle);

    if(proxy == nullptr)
        return false;

    proxy->sound = sound;
    proxy->voiceRequest = 0;    // forces the mixer to drop the old voice
    return true;
}

bool FAudioScene::UpdateSourceSettings(const FAudioSourceProxyHandle handle, const FSoundSettings& settings)
{
    FAudioSourceProxy* proxy = sourceProxyPool.Resolve(handle);

    if(proxy == nullptr)
        return false;

    proxy->settings = settings;
    return true;
}

bool FAudioScene::PlaySource(const FAudioSourceProxyHandle handle)
{
    FAudioSourceProxy* proxy = sourceProxyPool.Resolve(handle);

    if(proxy == nullptr)
        return false;

    ++proxy->playRequest;
    return true;
}

bool FAudioScene::StopSource(const FAudioSourceProxyHandle handle)
{
    FAudioSourceProxy* proxy = sourceProxyPool.Resolve(handle);

    if(proxy == nullptr)
        return false;

    proxy->playRequest = 0;
    proxy->voiceRequest = 0;
    return true;
}

FAudioSourceProxy* FAudioScene::ResolveSource(const FAudioSourceProxyHandle handle)
{
    return sourceProxyPool.Resolve(handle);
}

}