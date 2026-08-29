#pragma once

#include <miniaudio.h>
#include <string>
#include <vector>

// ===== 导出宏 =====
#ifdef _WIN32
    #ifdef VIRE_AUDIO_EXPORTS
        #define VIRE_AUDIO_API __declspec(dllexport)
    #else
        #define VIRE_AUDIO_API __declspec(dllimport)
    #endif
#else
    #define VIRE_AUDIO_API __attribute__((visibility("default")))
#endif

namespace vire::audio {

struct SoundHandle {
    ma_sound sound;
    bool valid = false;
    std::string path;
};

class VIRE_AUDIO_API AudioEngine {
public:
    static AudioEngine& Instance();

    bool Initialize();
    void Shutdown();
    void Update();

    SoundHandle* LoadSound(const std::string& path);
    void UnloadSound(SoundHandle* handle);

    void Play(SoundHandle* handle, float volume = 1.0f, float pitch = 1.0f, bool loop = false);
    void Stop(SoundHandle* handle);
    void Pause(SoundHandle* handle);
    void Resume(SoundHandle* handle);
    bool IsPlaying(SoundHandle* handle);

    void SetVolume(SoundHandle* handle, float volume);
    void SetPitch(SoundHandle* handle, float pitch);
    void SetPan(SoundHandle* handle, float pan);

    ma_engine* GetEngine() { return &m_engine; }

private:
    AudioEngine() = default;
    ~AudioEngine() { Shutdown(); }

    ma_engine m_engine;
    bool m_initialized = false;
    std::vector<SoundHandle*> m_sounds;
};

} // namespace vire::audio