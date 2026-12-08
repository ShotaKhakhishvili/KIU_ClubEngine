#include <Engine/World/UWorld.h>
#include <Engine/Actors/APlayerController.h>
#include <Engine/Systems/AudioSystem.h>
#include <Engine/Systems/WorldSystem.h>

namespace CE
{

const char* AudioSystem::GetName()  const noexcept  { return "Audio System"; }

AudioSystem::AudioSystem(WorldSystem* worldSystem, const Audio::FBackend backend)
{
    this->worldSystem = worldSystem;
    this->backend = backend;
}

bool AudioSystem::Init()
{
    mixer = std::make_unique<AudioMixer>(backend, deviceDesc);
    return mixer != nullptr;
}

void AudioSystem::Shutdown()
{
    mixer.reset();
}

int AudioSystem::Update(float dt)
{
    (void)dt;

    UWorld& world = worldSystem->GetWorld();
    mixer->Update(world.GetAudioScene(), BuildListener(world));

    return 0;
}

void AudioSystem::SetBackend(const Audio::FBackend newBackend)
{
    backend = newBackend;

    if (mixer)
        mixer->SetBackend(backend);
}

FAudioListener AudioSystem::BuildListener(const UWorld& world) const
{
    FAudioListener listener;

    const APlayerController* playerController = world.GetFirstPlayerController();

    if (!playerController || playerController->IsPendingDestroy())
        return listener;

    const FMinimalViewInfo view = playerController->GetCameraManager().GetCameraView();

    listener.position = view.pos;
    listener.right = view.rot.GetRight();

    return listener;
}

}