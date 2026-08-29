#define MINIAUDIO_IMPLEMENTATION
#include <VireComponent_Audio/AudioEngine.h>
#include <iostream>

namespace vire::audio {

AudioEngine& AudioEngine::Instance() {
    static AudioEngine instance;
    return instance;
}

bool AudioEngine::Initialize() {
    if (m_initialized) return true;

    if (ma_engine_init(nullptr, &m_engine) != MA_SUCCESS) {
        std::cerr << "[AudioEngine] Failed to initialize." << std::endl;
        return false;
    }

    m_initialized = true;
    std::cout << "[AudioEngine] Initialized." << std::endl;
    return true;
}

void AudioEngine::Shutdown() {
    if (!m_initialized) return;

    for (auto* s : m_sounds) {
        if (s->valid) {
            ma_sound_uninit(&s->sound);
        }
        delete s;
    }
    m_sounds.clear();

    ma_engine_uninit(&m_engine);
    m_initialized = false;
    std::cout << "[AudioEngine] Shutdown." << std::endl;
}

void AudioEngine::Update() {
    // 无需手动更新
}

SoundHandle* AudioEngine::LoadSound(const std::string& path) {
    if (!m_initialized) return nullptr;

    SoundHandle* handle = new SoundHandle();
    if (ma_sound_init_from_file(&m_engine, path.c_str(), 0, nullptr, nullptr, &handle->sound) != MA_SUCCESS) {
        std::cerr << "[AudioEngine] Failed to load: " << path << std::endl;
        delete handle;
        return nullptr;
    }

    handle->valid = true;
    handle->path = path;
    m_sounds.push_back(handle);
    std::cout << "[AudioEngine] Loaded: " << path << std::endl;
    return handle;
}

void AudioEngine::UnloadSound(SoundHandle* handle) {
    if (!handle || !handle->valid) return;
    ma_sound_uninit(&handle->sound);
    handle->valid = false;

    for (auto it = m_sounds.begin(); it != m_sounds.end(); ++it) {
        if (*it == handle) {
            m_sounds.erase(it);
            delete handle;
            break;
        }
    }
}

void AudioEngine::Play(SoundHandle* handle, float volume, float pitch, bool loop) {
    if (!handle || !handle->valid) return;
    ma_sound_set_volume(&handle->sound, volume);
    ma_sound_set_pitch(&handle->sound, pitch);
    ma_sound_set_looping(&handle->sound, loop ? 1 : 0);
    ma_sound_start(&handle->sound);
}

void AudioEngine::Stop(SoundHandle* handle) {
    if (!handle || !handle->valid) return;
    ma_sound_stop(&handle->sound);
}

void AudioEngine::Pause(SoundHandle* handle) {
    if (!handle || !handle->valid) return;
    ma_sound_stop(&handle->sound);
}

void AudioEngine::Resume(SoundHandle* handle) {
    if (!handle || !handle->valid) return;
    ma_sound_start(&handle->sound);
}

bool AudioEngine::IsPlaying(SoundHandle* handle) {
    if (!handle || !handle->valid) return false;
    return ma_sound_is_playing(&handle->sound) != 0;
}

void AudioEngine::SetVolume(SoundHandle* handle, float volume) {
    if (!handle || !handle->valid) return;
    ma_sound_set_volume(&handle->sound, volume);
}

void AudioEngine::SetPitch(SoundHandle* handle, float pitch) {
    if (!handle || !handle->valid) return;
    ma_sound_set_pitch(&handle->sound, pitch);
}

void AudioEngine::SetPan(SoundHandle* handle, float pan) {
    if (!handle || !handle->valid) return;
    ma_sound_set_pan(&handle->sound, pan);
}

} // namespace vire::audio