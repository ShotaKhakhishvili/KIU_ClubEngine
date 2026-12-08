#pragma once

#include <Core/Delegate/TMulticastDelegate.h>
#include <Core/Containers/TPool.h>

#include <Audio/Scene/FAudioSourceProxy.h>

namespace CE
{

class FAudioScene
{
public:
    FAudioSourceProxyHandle AddSource                       (const FAudioSourceProxy& newProxy);
    bool                    RemoveSource                    (const FAudioSourceProxyHandle& proxyToRemove);

    bool                    UpdateSourceTransform           (FAudioSourceProxyHandle handle, const FTransform& transform);
    bool                    UpdateSourceSound               (FAudioSourceProxyHandle handle, TObjectHandle<USound> sound);
    bool                    UpdateSourceSettings            (FAudioSourceProxyHandle handle, const FSoundSettings& settings);

    bool                    PlaySource                      (FAudioSourceProxyHandle handle);
    bool                    StopSource                      (FAudioSourceProxyHandle handle);

    FAudioSourceProxy*      ResolveSource                   (FAudioSourceProxyHandle handle);

    template<typename F>
    void ForEachSource(F&& func);

    template<typename F>
    void ForEachSource(F&& func) const;

    TMulticastDelegate<FAudioSourceProxyHandle> OnSourceFinished;

private:
    TPool<FAudioSourceProxy> sourceProxyPool;

};

}

#include "FAudioScene.inl"