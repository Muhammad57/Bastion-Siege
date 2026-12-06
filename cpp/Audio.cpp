// Owner: Muhammad Asif
#include "Audio.hpp"
#include <algorithm>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iostream>

namespace {
constexpr const char* effects[SOUND_COUNT] = {
    "button_click.wav", "invalid_action.wav", "tower_place.wav", "tower_upgrade.wav",
    "tower_repair.wav", "tower_sell.wav", "tower_destroy.wav", "archer_shoot.wav",
    "arrow_impact.wav", "cannon_fire.wav", "cannon_explosion.wav", "frost_attack.wav",
    "frost_impact.wav", "goblin_death.wav", "orc_death.wav", "enemy_death.wav",
    "boss_death.wav", "boss_attack.wav", "summon.wav", "wave_complete.wav"
};

constexpr const char* tracks[] = {
    "", "fantasy_theme.ogg", "epic_theme.ogg", "victory_theme.ogg", "defeat_theme.ogg"
};

int priority(SoundCue cue) {
    if (cue == SOUND_BOSS_DIES || cue == SOUND_DESTROY || cue == SOUND_WAVE_CLEAR) {
        return 3;
    }
    if (cue == SOUND_ARCHER || cue == SOUND_ARROW_HIT || cue == SOUND_FROST ||
        cue == SOUND_FROST_HIT || cue == SOUND_ENEMY_DIES ||
        cue == SOUND_GOBLIN_DIES || cue == SOUND_ORC_DIES) {
        return 1;
    }
    return 2;
}

std::filesystem::path settingsFile() {
    const char* data = std::getenv("LOCALAPPDATA");
    if (data != nullptr && std::filesystem::path(data).is_absolute()) {
        return std::filesystem::path(data) / "BastionSiege" / "audio.txt";
    }
    return {};
}
}

Audio::Audio() : Audio(35, 75) {
}

Audio::Audio(int initialMusicVolume, int initialEffectsVolume)
    : musicVolume(std::clamp(initialMusicVolume, 0, 100)),
      effectsVolume(std::clamp(initialEffectsVolume, 0, 100)) {
    loadSettings();
    for (int i = 0; i < SOUND_COUNT; ++i) {
        const std::filesystem::path path = std::filesystem::path("assets/audio") / effects[i];
        loaded[i] = buffers[i].loadFromFile(path);
        if (!loaded[i]) {
            std::cerr << "Could not load sound effect: " << path.generic_string() << '\n';
        }
    }
}

Audio::~Audio() {
    stop();
    for (int i = 0; i < VOICE_COUNT; ++i) {
        delete voices[i];
    }
}

// Use a free effect voice when possible and let important sounds replace quieter events.
void Audio::play(SoundCue cue) {
    if (effectsMuted || effectsVolume == 0 || !loaded[cue]) {
        return;
    }
    // Very close hits share one audible cue instead of stacking identical clips.
    if (played[cue] && lastPlayed[cue].getElapsedTime().asSeconds() < 0.07f) {
        return;
    }
    int slot = -1;
    for (int i = 0; i < VOICE_COUNT; ++i) {
        if (voices[i] == nullptr || voices[i]->getStatus() == sf::SoundSource::Status::Stopped) {
            slot = i;
            break;
        }
        if (priority(cues[i]) < priority(cue) &&
            (slot == -1 || priority(cues[i]) < priority(cues[slot]))) {
            slot = i;
        }
    }
    if (slot == -1) {
        return;
    }
    if (voices[slot] == nullptr) {
        voices[slot] = new sf::Sound(buffers[cue]);
    } else {
        voices[slot]->stop();
        voices[slot]->setBuffer(buffers[cue]);
    }
    cues[slot] = cue;
    played[cue] = true;
    lastPlayed[cue].restart();
    int active = 1;
    for (int i = 0; i < VOICE_COUNT; ++i) {
        if (voices[i] != nullptr && voices[i]->getStatus() == sf::SoundSource::Status::Playing) {
            ++active;
        }
    }
    const float gain = active >= 4 ? 0.18f : 0.38f;
    for (int i = 0; i < VOICE_COUNT; ++i) {
        if (voices[i] != nullptr) {
            voices[i]->setVolume(effectsVolume * gain);
        }
    }
    voices[slot]->play();
}

// Switch the single music stream and loop only the background tracks.
void Audio::play(MusicTrack next) {
    if (track == next) {
        return;
    }
    music.stop();
    track = next;
    musicPaused = false;
    if (track == MUSIC_NONE) {
        return;
    }
    const std::filesystem::path path = std::filesystem::path("assets/audio") / tracks[track];
    if (!music.openFromFile(path)) {
        std::cerr << "Could not load music track: " << path.generic_string() << '\n';
        return;
    }
    music.setLooping(track == MUSIC_MENU || track == MUSIC_STONE);
    updateVolumes();
    music.play();
}

void Audio::pauseMusic(bool paused) {
    if (paused && music.getStatus() == sf::SoundSource::Status::Playing) {
        music.pause();
        musicPaused = true;
    } else if (!paused && musicPaused) {
        musicPaused = false;
        music.play();
    }
}

void Audio::stop() {
    play(MUSIC_NONE);
    for (int i = 0; i < VOICE_COUNT; ++i) {
        if (voices[i] != nullptr) {
            voices[i]->stop();
        }
    }
}

void Audio::updateVolumes() {
    music.setVolume(musicMuted ? 0.f : musicVolume * 0.30f);
    int active = 0;
    for (int i = 0; i < VOICE_COUNT; ++i) {
        if (voices[i] != nullptr && voices[i]->getStatus() == sf::SoundSource::Status::Playing) {
            ++active;
        }
    }
    const float gain = active >= 4 ? 0.18f : 0.38f;
    for (int i = 0; i < VOICE_COUNT; ++i) {
        if (voices[i] != nullptr) {
            voices[i]->setVolume(effectsMuted ? 0.f : effectsVolume * gain);
        }
    }
}

int Audio::getVolume(bool forMusic) const {
    return forMusic ? musicVolume : effectsVolume;
}

bool Audio::isMuted(bool forMusic) const {
    return forMusic ? musicMuted : effectsMuted;
}

void Audio::changeVolume(bool forMusic, int change) {
    int& volume = forMusic ? musicVolume : effectsVolume;
    volume = std::clamp(volume + change, 0, 100);
    updateVolumes();
    saveSettings();
}

void Audio::toggleMute(bool forMusic) {
    bool& muted = forMusic ? musicMuted : effectsMuted;
    muted = !muted;
    updateVolumes();
    saveSettings();
}

// Apply the saved settings only if the whole record is valid.
void Audio::loadSettings() {
    const auto path = settingsFile();
    if (path.empty()) {
        return;
    }
    std::ifstream file(path);
    int savedMusic, savedEffects, muteMusic, muteEffects;
    std::string extra;
    if (file >> savedMusic >> savedEffects >> muteMusic >> muteEffects &&
        !(file >> extra) && savedMusic >= 0 && savedMusic <= 100 &&
        savedEffects >= 0 && savedEffects <= 100 &&
        (muteMusic == 0 || muteMusic == 1) && (muteEffects == 0 || muteEffects == 1)) {
        musicVolume = savedMusic;
        effectsVolume = savedEffects;
        musicMuted = muteMusic == 1;
        effectsMuted = muteEffects == 1;
    }
}

void Audio::saveSettings() const {
    const auto path = settingsFile();
    if (path.empty()) {
        return;
    }
    std::error_code error;
    std::filesystem::create_directories(path.parent_path(), error);
    if (!error) {
        std::ofstream file(path);
        file << musicVolume << ' ' << effectsVolume << ' ' << musicMuted << ' ' << effectsMuted << '\n';
    }
}

