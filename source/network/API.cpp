/**
 * @file API.cpp
 * @brief 网易云音乐 API 实现
 *
 * 使用 nlohmann/json 解析 API 返回的 JSON 数据。
 */

#include "API.h"
#include "HttpClient.h"
#include <SDL2/SDL.h>
#include <json.hpp>
#include <sstream>

using json = nlohmann::json;

// --- 辅助宏：安全获取 JSON 字段 ---
#define JSON_GET_STRING(j, key, defaultVal) \
    (j.contains(key) && !j[key].is_null() ? j[key].get<std::string>() : defaultVal)
#define JSON_GET_INT(j, key, defaultVal) \
    (j.contains(key) && !j[key].is_null() ? j[key].get<long long>() : defaultVal)

// --- 解析单首歌曲 ---
static Song parseSong(const json& track) {
    Song song;
    song.id = JSON_GET_INT(track, "id", 0);
    song.name = JSON_GET_STRING(track, "name", "未知歌曲");

    // 歌手
    if (track.contains("ar") && track["ar"].is_array() && !track["ar"].empty()) {
        song.artistName = track["ar"][0].value("name", "未知歌手");
    } else if (track.contains("artists") && track["artists"].is_array() && !track["artists"].empty()) {
        song.artistName = track["artists"][0].value("name", "未知歌手");
    }

    // 专辑 + 封面
    if (track.contains("al") && !track["al"].is_null()) {
        song.albumName = track["al"].value("name", "");
        song.coverUrl = track["al"].value("picUrl", "");
    } else if (track.contains("album") && !track["album"].is_null()) {
        song.albumName = track["album"].value("name", "");
        song.coverUrl = track["album"].value("picUrl", "");
    }

    // 时长
    song.durationMs = (int)JSON_GET_INT(track, "dt", 0);

    return song;
}

// ============================================================
// 推荐歌单
// ============================================================

bool API::getRecommendedPlaylists(int limit, std::vector<Playlist>& playlists) {
    playlists.clear();

    std::string url = "/personalized?limit=" + std::to_string(limit);
    std::string response;

    int httpCode = HttpClient::getInstance().get(url, response);
    if (httpCode != 200 || response.empty()) {
        SDL_Log("[API] getRecommendedPlaylists failed: HTTP %d", httpCode);
        return false;
    }

    try {
        json j = json::parse(response);
        if (j.value("code", -1) != 200) {
            SDL_Log("[API] getRecommendedPlaylists: API error code %d", j.value("code", -1));
            return false;
        }

        auto& result = j["result"];
        if (!result.is_array()) return false;

        for (auto& item : result) {
            Playlist p;
            p.id = item.value("id", 0LL);
            p.name = item.value("name", "未知歌单");
            p.coverUrl = item.value("picUrl", "");
            p.playCount = item.value("playCount", 0LL);
            playlists.push_back(p);
        }

        SDL_Log("[API] getRecommendedPlaylists: got %zu playlists", playlists.size());
        return true;
    } catch (const std::exception& e) {
        SDL_Log("[API] JSON parse error: %s", e.what());
        return false;
    }
}

// ============================================================
// 歌单详情
// ============================================================

bool API::getPlaylistDetail(long long playlistId, Playlist& playlist) {
    std::string url = "/playlist/detail?id=" + std::to_string(playlistId);
    std::string response;

    int httpCode = HttpClient::getInstance().get(url, response);
    if (httpCode != 200 || response.empty()) return false;

    try {
        json j = json::parse(response);
        if (j.value("code", -1) != 200) return false;

        auto& pl = j["playlist"];
        playlist.id = pl.value("id", playlistId);
        playlist.name = pl.value("name", "未知歌单");
        playlist.coverUrl = pl.value("coverImgUrl", "");
        playlist.description = pl.value("description", "");
        playlist.playCount = pl.value("playCount", 0LL);

        playlist.songs.clear();
        auto& tracks = pl["tracks"];
        if (tracks.is_array()) {
            for (auto& track : tracks) {
                playlist.songs.push_back(parseSong(track));
            }
        }

        SDL_Log("[API] getPlaylistDetail: %zu songs", playlist.songs.size());
        return true;
    } catch (const std::exception& e) {
        SDL_Log("[API] JSON parse error: %s", e.what());
        return false;
    }
}

// ============================================================
// 歌曲 URL
// ============================================================

bool API::getSongUrl(long long songId, std::string& url) {
    url.clear();

    std::string reqUrl = "/song/url?id=" + std::to_string(songId);
    std::string response;

    int httpCode = HttpClient::getInstance().get(reqUrl, response);
    if (httpCode != 200 || response.empty()) return false;

    try {
        json j = json::parse(response);
        if (j.value("code", -1) != 200) return false;

        auto& data = j["data"];
        if (data.is_array() && !data.empty()) {
            url = data[0].value("url", "");
            int br = data[0].value("br", 0);
            SDL_Log("[API] getSongUrl: %s (%d kbps)", url.empty() ? "NO_URL" : "OK", br / 1000);
            return true;
        }
        return false;
    } catch (const std::exception& e) {
        SDL_Log("[API] JSON parse error: %s", e.what());
        return false;
    }
}

// ============================================================
// 搜索
// ============================================================

bool API::search(const std::string& keywords, int limit, SearchResult& result) {
    result.songs.clear();

    std::string encoded = HttpClient::getInstance().urlEncode(keywords);
    std::string url = "/search?keywords=" + encoded +
                      "&type=1&limit=" + std::to_string(limit);
    std::string response;

    int httpCode = HttpClient::getInstance().get(url, response);
    if (httpCode != 200 || response.empty()) return false;

    try {
        json j = json::parse(response);
        if (j.value("code", -1) != 200) return false;

        auto& songs = j["result"]["songs"];
        result.totalCount = j["result"].value("songCount", 0);

        if (songs.is_array()) {
            for (auto& song : songs) {
                result.songs.push_back(parseSong(song));
            }
        }

        SDL_Log("[API] search: %zu results (total: %d)", result.songs.size(), result.totalCount);
        return true;
    } catch (const std::exception& e) {
        SDL_Log("[API] JSON parse error: %s", e.what());
        return false;
    }
}
