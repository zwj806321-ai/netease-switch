/**
 * @file App.h
 * @brief 应用主框架 — 导航管理、页面路由、播放栏
 */

#pragma once

#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include "ui/UIView.h"
#include "ui/UIButton.h"
#include "ui/UILabel.h"
#include "ui/UIImageView.h"
#include "player/AudioPlayer.h"
#include "models/Models.h"

// 前向声明
class DiscoverPage;
class SearchPage;
class PlaylistDetailPage;
class NowPlayingPage;

enum class PageType {
    DISCOVER,
    SEARCH,
    NOW_PLAYING,
    PLAYLIST_DETAIL
};

class App {
public:
    App();
    ~App();

    /**
     * @brief 初始化应用
     * @return 成功返回 true
     */
    bool init(SDL_Window* window, SDL_Renderer* renderer);

    /**
     * @brief 清理
     */
    void cleanup();

    /**
     * @brief 每帧更新 + 渲染
     */
    void update(float deltaTime);
    void render();

    /**
     * @brief 处理事件
     */
    void handleEvent(const SDL_Event& event);

    /**
     * @brief 页面切换
     */
    void navigateTo(PageType page);
    void showPlaylistDetail(long long playlistId);

    /**
     * @brief 获取全局实例
     */
    static App* getInstance();

    // --- 访问器 ---
    SDL_Renderer* getRenderer() const;
    TTF_Font* getFont() const;
    TTF_Font* getTitleFont() const;

private:
    // 构建 UI
    void buildNavigationBar();
    void buildPlayerBar();
    void updatePlayerBar();

    // 输入处理
    void handleTouchDown(int x, int y);
    void handleTouchUp(int x, int y);
    void handleTouchMove(int x, int y);
    void handleControllerButton(const SDL_ControllerButtonEvent& btn);

    SDL_Window* m_window;
    SDL_Renderer* m_renderer;
    TTF_Font* m_font;
    TTF_Font* m_titleFont;

    // 根视图
    UIView* m_rootView;

    // 导航栏
    UIView* m_navBar;
    UIButton* m_btnDiscover;
    UIButton* m_btnSearch;
    UIButton* m_btnNowPlaying;
    UILabel* m_navTitle;

    // 内容区
    UIView* m_contentArea;

    // 播放栏
    UIView* m_playerBar;
    UIImageView* m_playerCover;
    UILabel* m_playerSongName;
    UILabel* m_playerArtist;
    UIButton* m_btnPrev;
    UIButton* m_btnPlayPause;
    UIButton* m_btnNext;
    UIView* m_progressBar;
    UIView* m_progressFill;

    // 页面
    DiscoverPage* m_discoverPage;
    SearchPage* m_searchPage;
    PlaylistDetailPage* m_playlistDetailPage;
    NowPlayingPage* m_nowPlayingPage;

    PageType m_currentPage;
    Playlist m_currentPlaylist;

    // 输入状态
    UIView* m_touchedView;

    // 字体路径
    std::string m_fontPath;

    static App* s_instance;
};
