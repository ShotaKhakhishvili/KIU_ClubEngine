#include <Core/ClubCore.h>

#include <Audio.Miniaudio/MAVoice.h>
#include <Audio.Miniaudio/MASound.h>

#include <miniaudio.h>

namespace CE::Audio
{

namespace
{
    ma_format ToMaFormat(const FSampleFormat format)
    {
        switch (format)
        {
            case FSampleFormat::F32: return ma_format_f32;
            case FSampleFormat::S16: return ma_format_s16;
            default:                return ma_format_unknown;
        }
    }
}

struct MAVoice::FMaState
{
    ma_audio_buffer_ref bufferRef{};
    ma_sound            sound{};
    bool                hasBufferRef = false;
    bool                hasSound     = false;
};

bool    MAVoice::IsValid()      const { return state->hasSound; }
uint32  MAVoice::GetSoundId()   const { return soundId; }

MAVoice::MAVoice(ma_engine& engine, const MASound& sound, const uint32 soundId)
    : state(std::make_unique<FMaState>())
    , soundId(soundId)
{
    constexpr ma_uint32 flags = MA_SOUND_FLAG_NO_SPATIALIZATION;
    ma_result result;

    if (sound.IsStreaming())
    {
#ifdef _WIN32
        result = ma_sound_init_from_file_w(&engine, sound.GetPath().c_str(), flags | MA_SOUND_FLAG_STREAM,
                                           nullptr, nullptr, &state->sound);
#else
        result = ma_sound_init_from_file(&engine, sound.GetPath().c_str(), flags | MA_SOUND_FLAG_STREAM,
                                         nullptr, nullptr, &state->sound);
#endif
    }
    else
    {
        const FSoundDesc& desc = sound.GetDesc();

        result = ma_audio_buffer_ref_init(ToMaFormat(desc.format), desc.channels,
                                          sound.GetData(), desc.frameCount, &state->bufferRef);

        if (result == MA_SUCCESS)
        {
            state->hasBufferRef = true;
            state->bufferRef.sampleRate = desc.sampleRate;
            result = ma_sound_init_from_data_source(&engine, &state->bufferRef, flags, nullptr, &state->sound);
        }
    }

    if (result != MA_SUCCESS)
    {
        CE_LOG(Error, "Failed To Create Audio Voice ({})", ma_result_description(result));
        return;
    }

    state->hasSound = true;
}

MAVoice::~MAVoice()
{
    if (state->hasSound)
        ma_sound_uninit(&state->sound);

    if (state->hasBufferRef)
        ma_audio_buffer_ref_uninit(&state->bufferRef);
}

void MAVoice::Start()
{
    if (!IsValid())
        return;

    ma_sound_seek_to_pcm_frame(&state->sound, 0);
    ma_sound_start(&state->sound);
}

void MAVoice::Stop()
{
    if (IsValid())
        ma_sound_stop(&state->sound);
}

bool MAVoice::IsPlaying() const
{
    return IsValid() && ma_sound_is_playing(&state->sound);
}

void MAVoice::SetVolume(const float volume)
{
    if (IsValid())
        ma_sound_set_volume(&state->sound, volume);
}

void MAVoice::SetPitch(const float pitch)
{
    if (IsValid() && pitch > 0.0f)
        ma_sound_set_pitch(&state->sound, pitch);
}

void MAVoice::SetPan(const float pan)
{
    if (IsValid())
        ma_sound_set_pan(&state->sound, pan);
}

void MAVoice::SetLooping(const bool loop)
{
    if (IsValid())
        ma_sound_set_looping(&state->sound, loop ? MA_TRUE : MA_FALSE);
}

}