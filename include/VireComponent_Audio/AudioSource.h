#pragma once

#include <VireCore/Component.h>
#include <string>

namespace vire::audio {

class SoundHandle;

class AudioSource : public core::Component {
public:
    std::string audioPath;
    float volume = 1.0f;
    float pitch = 1.0f;
    float pan = 0.0f;
    bool loop = false;
    bool playOnAwake = true;

    void Play();
    void Stop();
    void Pause();
    void Resume();
    bool IsPlaying() const;

    void SetVolume(float vol);
    void SetPitch(float pitch);
    void SetPan(float pan);

    // 生命周期
    void Awake() override;
    void Start() override;
    void Update(float dt) override;
    void OnDestroy() override;

    const char* GetTypeName() const override { return "AudioSource"; }

private:
    SoundHandle* m_handle = nullptr;
    bool m_loaded = false;
    bool m_playing = false;

    void LoadSound();
    void UnloadSound();
};

} // namespace vire::audio