cmake_minimum_required(VERSION 3.20)
project(VireComponent_Audio VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)

# ========== miniaudio ==========
include(FetchContent)
FetchContent_Declare(
    miniaudio
    GIT_REPOSITORY https://github.com/mackron/miniaudio.git
    GIT_TAG master
)
FetchContent_MakeAvailable(miniaudio)

# ========== 源文件 ==========
set(SOURCES
    src/AudioEngine.cpp
    src/AudioSource.cpp
    src/AudioAPI.cpp
)

add_library(VireComponent_Audio SHARED ${SOURCES})
target_compile_definitions(VireComponent_Audio PRIVATE VIRE_AUDIO_EXPORTS)

target_include_directories(VireComponent_Audio
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/src
        ${miniaudio_SOURCE_DIR}
)

target_link_libraries(VireComponent_Audio
    PRIVATE
        VireFoundation
        VireCore
)

target_compile_options(VireComponent_Audio PRIVATE /utf-8)
# ========== 测试程序 ==========
add_executable(AudioTest test/test_audio.cpp)
target_link_libraries(AudioTest PRIVATE 
    VireComponent_Audio 
    VireCore 
    VireFoundation
)

# 关键：添加 miniaudio 包含路径
target_include_directories(AudioTest PRIVATE ${miniaudio_SOURCE_DIR})
target_compile_options(AudioTest PRIVATE /utf-8)

# 设置运行目录为 Release（方便找 test.wav）
set_target_properties(AudioTest PROPERTIES RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/VireComponent_Audio/Release")

install(TARGETS VireComponent_Audio
    EXPORT VireAudioTargets
    RUNTIME DESTINATION bin
    LIBRARY DESTINATION lib
    ARCHIVE DESTINATION lib
)
install(DIRECTORY include/VireComponent_Audio DESTINATION include)