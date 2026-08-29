#include <VireComponent_Audio/AudioSource.h>
#include <VireComponent_Audio/AudioEngine.h>
#include <VireCore/GameObject.h>

namespace vire::audio {

void AudioSource::Awake() {
    m_handle = nullptr;
    m_loaded = false;
    m_playing = false;
}

void AudioSource::Start() {
    if (playOnAwake && !audioPath.empty()) {
        Play();
    }
}

void AudioSource::Update(float dt) {
    if (m_handle && m_playing) {
        m_playing = AudioEngine::Instance().IsPlaying(m_handle);
    }
}

void AudioSource::OnDestroy() {
    UnloadSound();
}

void AudioSource::LoadSound() {
    if (m_loaded || audioPath.empty()) return;
    m_handle = AudioEngine::Instance().LoadSound(audioPath);
    if (m_handle) m_loaded = true;
}

void AudioSource::UnloadSound() {
    if (m_handle) {
        AudioEngine::Instance().UnloadSound(m_handle);
        m_handle = nullptr;
        m_loaded = false;
        m_playing = false;
    }
}

void AudioSource::Play() {
    LoadSound();
    if (!m_handle) return;
    AudioEngine::Instance().Play(m_handle, volume, pitch, loop);
    m_playing = true;
}

void AudioSource::Stop() {
    if (!m_handle) return;
    AudioEngine::Instance().Stop(m_handle);
    m_playing = false;
}

void AudioSource::Pause() {
    if (!m_handle) return;
    AudioEngine::Instance().Pause(m_handle);
}

void AudioSource::Resume() {
    if (!m_handle) return;
    AudioEngine::Instance().Resume(m_handle);
    m_playing = true;
}

bool AudioSource::IsPlaying() const {
    return m_playing;
}

void AudioSource::SetVolume(float vol) {
    volume = vol;
    if (m_handle) AudioEngine::Instance().SetVolume(m_handle, vol);
}

void AudioSource::SetPitch(float p) {
    pitch = p;
    if (m_handle) AudioEngine::Instance().SetPitch(m_handle, p);
}

void AudioSource::SetPan(float p) {
    pan = p;
    if (m_handle) AudioEngine::Instance().SetPan(m_handle, p);
}

} // namespace vire::audios