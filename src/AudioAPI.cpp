#include <VireComponent_Audio/AudioAPI.h>
#include <VireComponent_Audio/AudioEngine.h>

#undef VIRE_API
#ifdef _WIN32
    #ifdef VIRE_AUDIO_EXPORTS
        #define VIRE_API __declspec(dllexport)
    #else
        #define VIRE_API __declspec(dllimport)
    #endif
#else
    #define VIRE_API __attribute__((visibility("default")))
#endif

using namespace vire::audio;

VIRE_API VireAudioEngineHandle vire_audio_create_engine() {
    auto& engine = AudioEngine::Instance();
    return engine.Initialize() ? &engine : nullptr;
}

VIRE_API void vire_audio_destroy_engine(VireAudioEngineHandle engine) {
    auto* e = reinterpret_cast<AudioEngine*>(engine);
    if (e) e->Shutdown();
}

VIRE_API void vire_audio_update(VireAudioEngineHandle engine) {
    auto* e = reinterpret_cast<AudioEngine*>(engine);
    if (e) e->Update();
}

VIRE_API void* vire_audio_load_sound(VireAudioEngineHandle engine, const char* path) {
    auto* e = reinterpret_cast<AudioEngine*>(engine);
    return e ? e->LoadSound(path) : nullptr;
}

VIRE_API void vire_audio_unload_sound(VireAudioEngineHandle engine, void* sound) {
    auto* e = reinterpret_cast<AudioEngine*>(engine);
    if (e) e->UnloadSound(reinterpret_cast<SoundHandle*>(sound));
}

VIRE_API void vire_audio_play_sound(VireAudioEngineHandle engine, void* sound, float volume, float pitch, int loop) {
    auto* e = reinterpret_cast<AudioEngine*>(engine);
    if (e) e->Play(reinterpret_cast<SoundHandle*>(sound), volume, pitch, loop != 0);
}

VIRE_API void vire_audio_stop_sound(VireAudioEngineHandle engine, void* sound) {
    auto* e = reinterpret_cast<AudioEngine*>(engine);
    if (e) e->Stop(reinterpret_cast<SoundHandle*>(sound));
}

VIRE_API void vire_audio_pause_sound(VireAudioEngineHandle engine, void* sound) {
    auto* e = reinterpret_cast<AudioEngine*>(engine);
    if (e) e->Pause(reinterpret_cast<SoundHandle*>(sound));
}

VIRE_API void vire_audio_resume_sound(VireAudioEngineHandle engine, void* sound) {
    auto* e = reinterpret_cast<AudioEngine*>(engine);
    if (e) e->Resume(reinterpret_cast<SoundHandle*>(sound));
}

VIRE_API int vire_audio_is_playing(VireAudioEngineHandle engine, void* sound) {
    auto* e = reinterpret_cast<AudioEngine*>(engine);
    return e ? (e->IsPlaying(reinterpret_cast<SoundHandle*>(sound)) ? 1 : 0) : 0;
}

VIRE_API void vire_audio_set_volume(VireAudioEngineHandle engine, void* sound, float volume) {
    auto* e = reinterpret_cast<AudioEngine*>(engine);
    if (e) e->SetVolume(reinterpret_cast<SoundHandle*>(sound), volume);
}

VIRE_API void vire_audio_set_pitch(VireAudioEngineHandle engine, void* sound, float pitch) {
    auto* e = reinterpret_cast<AudioEngine*>(engine);
    if (e) e->SetPitch(reinterpret_cast<SoundHandle*>(sound), pitch);
}

VIRE_API void vire_audio_set_pan(VireAudioEngineHandle engine, void* sound, float pan) {
    auto* e = reinterpret_cast<AudioEngine*>(engine);
    if (e) e->SetPan(reinterpret_cast<SoundHandle*>(sound), pan);
}