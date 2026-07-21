/**
 * @file Models.h
 * @brief 数据模型定义 — Song, Playlist, SearchResult
 *
 * 对应 NeteaseCloudMusicApi 返回的 JSON 结构。
 * API 参考：docs/05-api-reference.md
 */

#pragma once

#include <string>
#include <vector>

// ============================================================
// 歌曲
// ============================================================

struct Song {
    long long id;               // 歌曲 ID
    std::string name;           // 歌曲名
    std::string artistName;    // 歌手名（取第一个）
    std::string albumName;     // 专辑名
    std::string coverUrl;      // 封面图 URL
    std::string audioUrl;      // 播放地址（从 /song/url 获取）
    int durationMs;            // 时长（毫秒）

    Song() : id(0), durationMs(0) {}

    // 格式化时长 "mm:ss"
    std::string getDurationString() const {
        int totalSec = durationMs / 1000;
        int min = totalSec / 60;
        int sec = totalSec % 60;
        char buf[16];
        snprintf(buf, sizeof(buf), "%02d:%02d", min, sec);
        return std::string(buf);
    }
};

// ============================================================
// 歌单
// ============================================================

struct Playlist {
    long long id;               // 歌单 ID
    std::string name;           // 歌单名称
    std::string coverUrl;      // 封面图 URL
    std::string description;   // 简介
    std::vector<Song> songs;   // 歌曲列表
    long long playCount;       // 播放次数

    Playlist() : id(0), playCount(0) {}

    // 格式化播放量
    std::string getPlayCountString() const {
        if (playCount < 10000) {
            return std::to_string(playCount);
        } else if (playCount < 100000000) {
            char buf[32];
            snprintf(buf, sizeof(buf), "%.1f万", playCount / 10000.0);
            return std::string(buf);
        } else {
            char buf[32];
            snprintf(buf, sizeof(buf), "%.1f亿", playCount / 100000000.0);
            return std::string(buf);
        }
    }
};

// ============================================================
// 搜索结果
// ============================================================

struct SearchResult {
    std::vector<Song> songs;
    int totalCount;

    SearchResult() : totalCount(0) {}
};
