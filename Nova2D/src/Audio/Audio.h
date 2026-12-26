#ifndef AUDIO_H
#define AUDIO_H

#include "../Logger/Logger.h"
#include <SDL3/SDL.h>
#include <SDL3/SDL_mixer.h>
#include <string>

// All game sounds. If audio is not available, every function safely does nothing.
namespace Audio {
    inline MIX_Mixer* mixer = nullptr;
    inline MIX_Track* helicopter = nullptr;
    inline MIX_Track* shoot = nullptr;
    inline MIX_Track* explosion = nullptr;
    inline MIX_Track* levelComplete = nullptr;

    inline MIX_Track* Load(const std::string& file, float volume) {
        const std::string path = "./assets/sounds/" + file;
        MIX_Audio* audio = MIX_LoadAudio(mixer, path.c_str(), true);
        if (!audio) {
            Logger::Err("Could not load sound " + path + ": " + SDL_GetError());
            return nullptr;
        }
        MIX_Track* track = MIX_CreateTrack(mixer);
        if (track) {
            MIX_SetTrackAudio(track, audio);
            MIX_SetTrackGain(track, volume);
        }
        return track;
    }

    inline void Init() {
        if (!MIX_Init()) return;
        mixer = MIX_CreateMixerDevice(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, nullptr);
        if (!mixer) {
            Logger::Log("Audio not available, the game will run without sound.");
            return;
        }
        // Volumes: 1.0 is the original loudness
        helicopter    = Load("helicopter.wav", 0.35f);
        shoot         = Load("shoot.wav", 0.5f);
        explosion     = Load("explosion.wav", 0.6f);
        levelComplete = Load("level-complete.wav", 0.8f);
    }

    inline void Play(MIX_Track* track) {
        if (track) MIX_PlayTrack(track, 0);
    }

    inline void PlayShoot()         { Play(shoot); }
    inline void PlayExplosion()     { Play(explosion); }
    inline void PlayLevelComplete() { Play(levelComplete); }

    // Loops the engine sound while "flying" is true
    inline void SetHelicopter(bool flying) {
        if (!helicopter || flying == MIX_TrackPlaying(helicopter)) return;
        if (flying) {
            SDL_PropertiesID options = SDL_CreateProperties();
            SDL_SetNumberProperty(options, MIX_PROP_PLAY_LOOPS_NUMBER, -1);
            MIX_PlayTrack(helicopter, options);
            SDL_DestroyProperties(options);
        } else {
            MIX_StopTrack(helicopter, 0);
        }
    }

    inline void Shutdown() {
        if (mixer) MIX_DestroyMixer(mixer);
        mixer = nullptr;
        helicopter = shoot = explosion = levelComplete = nullptr;
        MIX_Quit();
    }
}

#endif
