/**
 * @file API.h
 * @brief 网易云音乐 API 封装
 *
 * 封装 NeteaseCloudMusicApi 的 HTTP 调用和 JSON 解析。
 * 所有方法返回数据通过参数传出，返回 bool 表示成功/失败。
 *
 * API 文档参考：docs/05-api-reference.md
 */

#pragma once

#include "../models/Models.h"
#include <vector>

class API {
public:
    /**
     * @brief 获取推荐歌单
     * @param limit 获取数量（默认 20）
     * @param playlists 输出：歌单列表
     * @return 成功返回 true
     */
    static bool getRecommendedPlaylists(int limit, std::vector<Playlist>& playlists);

    /**
     * @brief 获取歌单详情（含歌曲列表）
     * @param playlistId 歌单 ID
     * @param playlist 输出：完整的歌单信息
     * @return 成功返回 true
     */
    static bool getPlaylistDetail(long long playlistId, Playlist& playlist);

    /**
     * @brief 获取歌曲播放地址
     * @param songId 歌曲 ID
     * @param url 输出：音频 URL（可能为空）
     * @return 成功返回 true（url 为空表示无版权）
     */
    static bool getSongUrl(long long songId, std::string& url);

    /**
     * @brief 搜索
     * @param keywords 搜索关键词
     * @param limit 结果数量（默认 30）
     * @param result 输出：搜索结果
     * @return 成功返回 true
     */
    static bool search(const std::string& keywords, int limit, SearchResult& result);
};
