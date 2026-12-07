#include <Audio.Miniaudio/NullAudioDevice.h>

namespace CE::Audio
{

bool NullAudioDevice::Init(const FDeviceDesc&)  { return true;  }
void NullAudioDevice::Shutdown()                {               }

SoundHandle NullAudioDevice::CreateSound(const FSoundDesc&, const void*)                            { return SoundHandle{ nextSoundHandle++ }; }
SoundHandle NullAudioDevice::CreateStreamingSound(const FSoundDesc&, const std::filesystem::path&)  { return SoundHandle{ nextSoundHandle++ }; }
void        NullAudioDevice::DestroySound(SoundHandle)                                              {}

VoiceHandle NullAudioDevice::CreateVoice(SoundHandle)           { return VoiceHandle{ nextVoiceHandle++ }; }
void        NullAudioDevice::DestroyVoice(VoiceHandle)          {}

void        NullAudioDevice::StartVoice(VoiceHandle)            {               }
void        NullAudioDevice::StopVoice(VoiceHandle)             {               }
bool        NullAudioDevice::IsVoicePlaying(VoiceHandle) const  { return false; }

void        NullAudioDevice::SetVoiceVolume(VoiceHandle, float) {               }
void        NullAudioDevice::SetVoicePitch(VoiceHandle, float)  {               }
void        NullAudioDevice::SetVoicePan(VoiceHandle, float)    {               }
void        NullAudioDevice::SetVoiceLooping(VoiceHandle, bool) {               }

void        NullAudioDevice::SetMasterVolume(float)             {               }

}