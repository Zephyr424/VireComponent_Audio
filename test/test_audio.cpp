#include <VireComponent_Audio/AudioEngine.h>
#include <iostream>
#include <thread>
#include <chrono>

using namespace vire::audio;

int main() {
    std::cout << "=== VireComponent_Audio Test ===" << std::endl;

    auto& engine = AudioEngine::Instance();
    if (!engine.Initialize()) {
        std::cerr << "Failed to initialize audio engine!" << std::endl;
        return 1;
    }

    // 加载音频文件 (请确保 test.wav 存在于当前目录)
    SoundHandle* sound = engine.LoadSound("test.wav");
    if (!sound) {
        std::cerr << "Failed to load test.wav! Place a WAV file in the current directory." << std::endl;
        engine.Shutdown();
        return 1;
    }

    std::cout << "Playing sound..." << std::endl;
    engine.Play(sound, 0.8f, 1.0f, false);

    // 播放 3 秒
    std::this_thread::sleep_for(std::chrono::seconds(3));

    std::cout << "Stopping sound..." << std::endl;
    engine.Stop(sound);

    engine.UnloadSound(sound);
    engine.Shutdown();

    std::cout << "Test complete." << std::endl;
    return 0;
}