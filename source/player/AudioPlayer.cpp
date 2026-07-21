/**
 * @file AudioPlayer.cpp
 * @brief AudioPlayer 实现
 */

#include "AudioPlayer.h"
#include "../network/API.h"
#include <SDL2/SDL.h>
#include <SDL2/SDL_mixer.h>

AudioPlayer& AudioPlayer::getInstance() {
    static AudioPlayer instance;
    return instance;
}

AudioPlayer::AudioPlayer()
    : m_initialized(false)
    , m_playing(false)
    , m_paused(false)
    , m_currentIndex(-1)
    , m_currentMusic(nullptr)
    , m_currentUrl("")
    , m_onSongChanged(nullptr)
    , m_onStateChanged(nullptr)
    , m_volume(MIX_MAX_VOLUME)
{
}

AudioPlayer::~AudioPlayer() {
    cleanup();
}

bool AudioPlayer::init() {
    if (m_initialized) return true;

    // SDL2_mixer 初始化：44.1kHz, MP3, 2 channels, 2048 buffer
    int flags = MIX_INIT_MP3;
    int initted = Mix_Init(flags);
    if ((initted & flags) != flags) {
        SDL_Log("[AudioPlayer] Mix_Init failed: %s", Mix_GetError());
        return false;
    }

    if (Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, 2, 2048) < 0) {
        SDL_Log("[AudioPlayer] Mix_OpenAudio failed: %s", Mix_GetError());
        Mix_Quit();
        return false;
    }

    Mix_VolumeMusic(m_volume);

    m_initialized = true;
    SDL_Log("[AudioPlayer] Initialized");
    return true;
}

void AudioPlayer::cleanup() {
    stop();
    if (m_initialized) {
        Mix_CloseAudio();
        Mix_Quit();
        m_initialized = false;
    }
}

// --- 播放控制 ---

void AudioPlayer::play(const std::string& url) {
    stop();
    loadAndPlay(url);
}

void AudioPlayer::playSong(const Song& song) {
    // 先获取播放 URL
    std::string url;
    if (API::getSongUrl(song.id, url) && !url.empty()) {
        play(url);

        // 触发回调
        if (m_onSongChanged) {
            m_onSongChanged(song);
        }
    } else {
        SDL_Log("[AudioPlayer] Cannot play song: no URL (id=%lld)", song.id);
    }
}

void AudioPlayer::pause() {
    if (m_playing && !m_paused) {
        Mix_PauseMusic();
        m_paused = true;

        if (m_onStateChanged) m_onStateChanged(false);
    }
}

void AudioPlayer::resume() {
    if (m_paused) {
        Mix_ResumeMusic();
        m_paused = false;

        if (m_onStateChanged) m_onStateChanged(true);
    }
}

void AudioPlayer::stop() {
    if (m_currentMusic) {
        Mix_FreeMusic(m_currentMusic);
        m_currentMusic = nullptr;
    }
    m_playing = false;
    m_paused = false;

    if (m_onStateChanged) m_onStateChanged(false);
}

void AudioPlayer::togglePlayPause() {
    if (m_playing && !m_paused) {
        pause();
    } else if (m_paused) {
        resume();
    }
}

// --- 播放列表 ---

void AudioPlayer::setPlaylist(const std::vector<Song>& songs, int startIndex) {
    m_playlist = songs;
    m_currentIndex = startIndex;

    if (startIndex >= 0 && startIndex < (int)songs.size()) {
        playSong(songs[startIndex]);
    }
}

void AudioPlayer::next() {
    if (m_playlist.empty()) return;

    m_currentIndex = (m_currentIndex + 1) % (int)m_playlist.size();
    playSong(m_playlist[m_currentIndex]);
}

void AudioPlayer::previous() {
    if (m_playlist.empty()) return;

    m_currentIndex--;
    if (m_currentIndex < 0) {
        m_currentIndex = (int)m_playlist.size() - 1;
    }
    playSong(m_playlist[m_currentIndex]);
}

// --- 状态 ---

bool AudioPlayer::isPlaying() const {
    return m_playing && !m_paused;
}

bool AudioPlayer::isPaused() const {
    return m_paused;
}

double AudioPlayer::getPosition() const {
    // Mix_GetMusicPosition not available on Switch SDL2_mixer
    if (!m_playing || !m_currentMusic) return 0.0;
    return 0.0;  // TODO: track position manually
}

double AudioPlayer::getDuration() const {
    // Mix_MusicDuration not available on Switch SDL2_mixer
    if (m_currentIndex >= 0 && m_currentIndex < (int)m_playlist.size()) {
        return m_playlist[m_currentIndex].durationMs / 1000.0;
    }
    return 0.0;
}

double AudioPlayer::getProgress() const {
    double dur = getDuration();
    if (dur <= 0.0) return 0.0;
    return getPosition() / dur;
}

void AudioPlayer::seek(double positionSec) {
    if (m_currentMusic && m_playing) {
        Mix_SetMusicPosition(positionSec);
    }
}

int AudioPlayer::getVolume() const {
    return m_volume;
}

void AudioPlayer::setVolume(int vol) {
    m_volume = vol;
    Mix_VolumeMusic(m_volume);
}

const Song& AudioPlayer::getCurrentSong() const {
    if (m_currentIndex >= 0 && m_currentIndex < (int)m_playlist.size()) {
        return m_playlist[m_currentIndex];
    }
    return m_emptySong;
}

// --- 回调 ---

void AudioPlayer::setOnSongChanged(std::function<void(const Song&)> callback) {
    m_onSongChanged = callback;
}

void AudioPlayer::setOnStateChanged(std::function<void(bool)> callback) {
    m_onStateChanged = callback;
}

// --- 每帧更新 ---

void AudioPlayer::update() {
    // 检查播放是否结束
    if (m_playing && !m_paused && m_currentMusic) {
        if (!Mix_PlayingMusic()) {
            // 当前曲目播放完毕，自动下一首
            SDL_Log("[AudioPlayer] Track finished, playing next");
            next();
        }
    }
}

// --- 内部 ---

bool AudioPlayer::loadAndPlay(const std::string& url) {
    if (url.empty()) return false;

    m_currentUrl = url;
    m_currentMusic = Mix_LoadMUS(url.c_str());

    if (!m_currentMusic) {
        SDL_Log("[AudioPlayer] Mix_LoadMUS failed: %s (url: %s)",
                Mix_GetError(), url.c_str());
        m_playing = false;
        return false;
    }

    if (Mix_PlayMusic(m_currentMusic, 0) < 0) {
        SDL_Log("[AudioPlayer] Mix_PlayMusic failed: %s", Mix_GetError());
        Mix_FreeMusic(m_currentMusic);
        m_currentMusic = nullptr;
        m_playing = false;
        return false;
    }

    m_playing = true;
    m_paused = false;

    if (m_onStateChanged) m_onStateChanged(true);

    SDL_Log("[AudioPlayer] Now playing: %s", url.c_str());
    return true;
}

void AudioPlayer::playCurrentIndex() {
    if (m_currentIndex >= 0 && m_currentIndex < (int)m_playlist.size()) {
        playSong(m_playlist[m_currentIndex]);
    }
}
