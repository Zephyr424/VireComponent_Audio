#pragma once

#include <stdint.h>
#include <stddef.h>

#ifdef _WIN32
    #ifdef VIRE_AUDIO_EXPORTS
        #define VIRE_API __declspec(dllexport)
    #else
        #define VIRE_API __declspec(dllimport)
    #endif
#else
    #define VIRE_API __attribute__((visibility("default")))
#endif

#ifdef __cplusplus
extern "C" {
#endif

typedef void* VireAudioEngineHandle;
typedef void* VireAudioSourceHandle;

// 创建/销毁引擎
VIRE_API VireAudioEngineHandle vire_audio_create_engine(void);
VIRE_API void vire_audio_destroy_engine(VireAudioEngineHandle engine);
VIRE_API void vire_audio_update(VireAudioEngineHandle engine);

// 加载/卸载声音
VIRE_API void* vire_audio_load_sound(VireAudioEngineHandle engine, const char* path);
VIRE_API void vire_audio_unload_sound(VireAudioEngineHandle engine, void* sound);

// 播放控制
VIRE_API void vire_audio_play_sound(VireAudioEngineHandle engine, void* sound, float volume, float pitch, int loop);
VIRE_API void vire_audio_stop_sound(VireAudioEngineHandle engine, void* sound);
VIRE_API void vire_audio_pause_sound(VireAudioEngineHandle engine, void* sound);
VIRE_API void vire_audio_resume_sound(VireAudioEngineHandle engine, void* sound);
VIRE_API int vire_audio_is_playing(VireAudioEngineHandle engine, void* sound);

// 参数控制
VIRE_API void vire_audio_set_volume(VireAudioEngineHandle engine, void* sound, float volume);
VIRE_API void vire_audio_set_pitch(VireAudioEngineHandle engine, void* sound, float pitch);
VIRE_API void vire_audio_set_pan(VireAudioEngineHandle engine, void* sound, float pan);

#ifdef __cplusplus
}
#endif