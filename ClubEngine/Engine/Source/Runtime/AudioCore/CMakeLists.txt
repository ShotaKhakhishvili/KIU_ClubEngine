file(GLOB_RECURSE CEAUDIOCORE_PUBLIC  CONFIGURE_DEPENDS "Public/*.h" "Public/*.hpp" "Public/*.inl")
file(GLOB_RECURSE CEAUDIOCORE_PRIVATE CONFIGURE_DEPENDS "Private/*.cpp" "Private/*.c")

add_library(CEAudioCore ${CE_MODULE_TYPE}
    ${CEAUDIOCORE_PUBLIC}
    ${CEAUDIOCORE_PRIVATE}
)

add_library(ClubEngine::AudioCore ALIAS CEAudioCore)

set_target_properties(CEAudioCore PROPERTIES OUTPUT_NAME "ClubEngine-AudioCore")

target_include_directories(CEAudioCore
    PUBLIC  ${CMAKE_CURRENT_SOURCE_DIR}/Public
    PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/Private
)

target_link_libraries(CEAudioCore
    PUBLIC
       ClubEngine::Core
)

target_compile_definitions(CEAudioCore PRIVATE CEAUDIOCORE_BUILD)

ce_apply_warnings(CEAudioCore)