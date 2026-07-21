/**
 * @file AudioPlayer.h
 * @brief 音频播放器 — 基于 SDL2_mixer 的 MP3 播放控制
 */

#pragma once

#include <string>
#include <functional>
#include <SDL2/SDL_mixer.h>
#include "../models/Models.h"

class AudioPlayer {
public:
    static AudioPlayer& getInstance();

    /**
     * @brief 初始化音频系统
     * @return 成功返回 true
     */
    bool init();

    /**
     * @brief 清理
     */
    void cleanup();

    // --- 播放控制 ---

    void play(const std::string& url);
    void playSong(const Song& song);
    void pause();
    void resume();
    void stop();
    void togglePlayPause();

    // --- 播放列表 ---

    void setPlaylist(const std::vector<Song>& songs, int startIndex = 0);
    void next();
    void previous();

    // --- 状态 ---

    bool isPlaying() const;
    bool isPaused() const;

    double getPosition() const;     // 秒
    double getDuration() const;     // 秒
    double getProgress() const;     // 0.0 ~ 1.0

    void seek(double positionSec);

    int getVolume() const;          // 0 ~ 128
    void setVolume(int vol);        // 0 ~ 128

    const Song& getCurrentSong() const;

    // --- 回调 ---

    void setOnSongChanged(std::function<void(const Song&)> callback);
    void setOnStateChanged(std::function<void(bool isPlaying)> callback);

    // --- 每帧更新 ---

    void update();

private:
    AudioPlayer();
    ~AudioPlayer();

    AudioPlayer(const AudioPlayer&) = delete;
    AudioPlayer& operator=(const AudioPlayer&) = delete;

    bool loadAndPlay(const std::string& url);
    void playCurrentIndex();

    // 状态
    bool m_initialized;
    bool m_playing;
    bool m_paused;

    // 播放列表
    std::vector<Song> m_playlist;
    int m_currentIndex;
    Song m_emptySong;

    // 当前播放的音乐
    Mix_Music* m_currentMusic;
    std::string m_currentUrl;

    // 回调
    std::function<void(const Song&)> m_onSongChanged;
    std::function<void(bool)> m_onStateChanged;

    // 音量
    int m_volume;
};
