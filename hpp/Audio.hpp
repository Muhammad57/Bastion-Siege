// Owner: Muhammad Asif
#ifndef AUDIO_HPP
#define AUDIO_HPP

#include <SFML/Audio.hpp>
#include <SFML/System/Clock.hpp>

enum SoundCue {
    SOUND_CLICK, SOUND_INVALID, SOUND_PLACE, SOUND_UPGRADE, SOUND_REPAIR,
    SOUND_SELL, SOUND_DESTROY, SOUND_ARCHER, SOUND_ARROW_HIT, SOUND_CANNON,
    SOUND_EXPLOSION, SOUND_FROST, SOUND_FROST_HIT, SOUND_GOBLIN_DIES,
    SOUND_ORC_DIES, SOUND_ENEMY_DIES, SOUND_BOSS_DIES, SOUND_BOSS_ACTION,
    SOUND_SUMMON, SOUND_WAVE_CLEAR, SOUND_COUNT
};

enum MusicTrack { MUSIC_NONE, MUSIC_MENU, MUSIC_STONE, MUSIC_VICTORY, MUSIC_DEFEAT };

// Owns the music stream, effect buffers and the sound voices that use them.
class Audio {
private:
    static constexpr int VOICE_COUNT = 8;
    sf::Music music;
    sf::SoundBuffer buffers[SOUND_COUNT];
    bool loaded[SOUND_COUNT]{};
    sf::Sound* voices[VOICE_COUNT]{}; // Audio owns these and deletes them before the buffers.
    SoundCue cues[VOICE_COUNT]{};
    sf::Clock lastPlayed[SOUND_COUNT];
    bool played[SOUND_COUNT]{};
    MusicTrack track = MUSIC_NONE;
    bool musicPaused = false;
    int musicVolume;
    int effectsVolume;
    bool musicMuted = false;
    bool effectsMuted = false;

    void updateVolumes();
    void loadSettings();
    void saveSettings() const;

public:
    Audio();
    Audio(int initialMusicVolume, int initialEffectsVolume);
    ~Audio();
    Audio(const Audio&) = delete;
    Audio& operator=(const Audio&) = delete;

    void play(SoundCue cue);
    void play(MusicTrack track);
    void pauseMusic(bool paused);
    void stop();

    int getVolume(bool forMusic) const;
    bool isMuted(bool forMusic) const;
    void changeVolume(bool forMusic, int change);
    void toggleMute(bool forMusic);
};

#endif

