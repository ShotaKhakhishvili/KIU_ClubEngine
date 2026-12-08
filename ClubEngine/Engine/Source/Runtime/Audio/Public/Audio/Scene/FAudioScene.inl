#pragma once

namespace CE
{

template<typename F>
void FAudioScene::ForEachSource(F&& func)
{
    sourceProxyPool.ForEach(std::forward<F>(func));
}

template<typename F>
void FAudioScene::ForEachSource(F&& func) const
{
    sourceProxyPool.ForEach(std::forward<F>(func));
}

}