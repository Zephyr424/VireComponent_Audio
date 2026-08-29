# VireComponent_Audio

Audio component module for VireEngine. Provides WAV/OGG playback with volume, pitch, and pan control using miniaudio.

## Features

- **AudioEngine** — Singleton audio server managing playback
- **AudioSource** — Component-based audio playback (volume, pitch, pan, loop)
- **Miniaudio Backend** — Lightweight, single-header audio library
- **C ABI Interface** — For editor integration and cross-module communication

## Dependencies

- [VireFoundation](https://github.com/Zephyr424/VireFoundation) — Math types and containers
- [VireCore](https://github.com/Zephyr424/VireCore) — GameObject and Component system
- **Miniaudio** — Automatically downloaded via CMake FetchContent

## Build

```bash
mkdir build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
cmake --build . --config Release
```


## Usage
```cpp
#include <VireComponent_Audio/AudioEngine.h>
#include <VireComponent_Audio/AudioSource.h>
#include <VireCore/GameObject.h>

using namespace vire::audio;

// Initialize engine
AudioEngine::Instance().Initialize();

// Create an audio source on a GameObject
GameObject go;
AudioSource* source = go.AddComponent<AudioSource>();
source->audioPath = "sound.wav";
source->volume = 0.8f;
source->playOnAwake = true;

// Or play manually
source->Play();

// Control playback
source->Stop();
source->Pause();
source->Resume();
source->SetVolume(0.5f);
source->SetPitch(1.2f);
source->SetPan(-0.5f);  // Left channel
```

## LICENSE
### MIT © 2026 Zephyr424

---