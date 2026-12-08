file(GLOB_RECURSE CEAUDIO_PUBLIC  CONFIGURE_DEPENDS "Public/*.h" "Public/*.hpp" "Public/*.inl")
file(GLOB_RECURSE CEAUDIO_PRIVATE CONFIGURE_DEPENDS "Private/*.cpp" "Private/*.c")

add_library(CEAudio ${CE_MODULE_TYPE}
        ${CEAUDIO_PUBLIC}
        ${CEAUDIO_PRIVATE}
)

add_library(ClubEngine::Audio ALIAS CEAudio)

set_target_properties(CEAudio PROPERTIES OUTPUT_NAME "ClubEngine-Audio")

target_include_directories(CEAudio
        PUBLIC  ${CMAKE_CURRENT_SOURCE_DIR}/Public
        PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/Private
)

target_link_libraries(CEAudio
    PUBLIC
        ClubEngine::Core
        ClubEngine::Asset
    PRIVATE
        ClubEngine::AudioMiniaudio
)

target_compile_definitions(CEAudio PRIVATE CEAUDIO_BUILD)

ce_apply_warnings(CEAudio)