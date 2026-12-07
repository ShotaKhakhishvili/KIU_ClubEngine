file(GLOB_RECURSE CEAUDIOMINIAUDIO_PUBLIC  CONFIGURE_DEPENDS "Public/*.h" "Public/*.hpp" "Public/*.inl")
file(GLOB_RECURSE CEAUDIOMINIAUDIO_PRIVATE CONFIGURE_DEPENDS "Private/*.cpp" "Private/*.c")

add_library(CEAudioMiniaudio ${CE_MODULE_TYPE}
    ${CEAUDIOMINIAUDIO_PUBLIC}
    ${CEAUDIOMINIAUDIO_PRIVATE}
        Private/MAVoice.cpp
        Private/NullAudioDevice.cpp
        Public/Audio.Miniaudio/NullAudioDevice.h
)

add_library(ClubEngine::AudioMiniaudio ALIAS CEAudioMiniaudio)

set_target_properties(CEAudioMiniaudio PROPERTIES OUTPUT_NAME "ClubEngine-AudioMiniaudio")

target_include_directories(CEAudioMiniaudio
    PUBLIC  ${CMAKE_CURRENT_SOURCE_DIR}/Public
    PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/Private
)

target_link_libraries(CEAudioMiniaudio
    PUBLIC
        ClubEngine::AudioCore
    PRIVATE
        ClubEngine::Core
        ThirdParty::miniaudio
)

target_compile_definitions(CEAudioMiniaudio PRIVATE CEAUDIOMINIAUDIO_BUILD)

ce_apply_warnings(CEAudioMiniaudio)