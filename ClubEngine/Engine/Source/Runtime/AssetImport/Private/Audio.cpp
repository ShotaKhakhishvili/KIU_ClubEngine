#include <AssetImport/Audio.h>

#include <miniaudio.h>

namespace CE_MA
{

namespace
{

bool OpenDecoder(const std::filesystem::path& path, ma_decoder& decoder)
{
    // f32 output, channels and sample rate left as in the file (0 = native)
    const ma_decoder_config config = ma_decoder_config_init(ma_format_f32, 0, 0);

#ifdef _WIN32
    return ma_decoder_init_file_w(path.c_str(), &config, &decoder) == MA_SUCCESS;
#else
    return ma_decoder_init_file(path.c_str(), &config, &decoder) == MA_SUCCESS;
#endif
}

void FillFormat(const ma_decoder& decoder, FAudioData& data)
{
    data.Channels   = decoder.outputChannels;
    data.SampleRate = decoder.outputSampleRate;
}

}

FAudioData LoadAudio(const std::filesystem::path& path)
{
    FAudioData data;

    ma_decoder decoder;
    if (!OpenDecoder(path, decoder))
        return data;

    FillFormat(decoder, data);

    // Read in chunks since some formats don't know their exact length up front
    constexpr ma_uint64 chunkFrames = 4096;
    std::vector<float> chunk(chunkFrames * data.Channels);

    while (true)
    {
        ma_uint64 framesRead = 0;
        const ma_result result = ma_decoder_read_pcm_frames(&decoder, chunk.data(), chunkFrames, &framesRead);

        data.Samples.insert(data.Samples.end(), chunk.begin(), chunk.begin() + framesRead * data.Channels);
        data.FrameCount += framesRead;

        if (result != MA_SUCCESS || framesRead < chunkFrames)
            break;
    }

    ma_decoder_uninit(&decoder);
    return data;
}

FAudioData ProbeAudio(const std::filesystem::path& path)
{
    FAudioData data;

    ma_decoder decoder;
    if (!OpenDecoder(path, decoder))
        return data;

    FillFormat(decoder, data);

    ma_uint64 frameCount = 0;
    if (ma_decoder_get_length_in_pcm_frames(&decoder, &frameCount) == MA_SUCCESS)
        data.FrameCount = frameCount;

    ma_decoder_uninit(&decoder);
    return data;
}

}