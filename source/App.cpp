/**
 * @file App.cpp
 * @brief 应用主框架实现
 */

#include "App.h"
#include "pages/DiscoverPage.h"
#include "pages/SearchPage.h"
#include "pages/PlaylistDetailPage.h"
#include "pages/NowPlayingPage.h"
#include "ui/Theme.h"
#include "network/HttpClient.h"
#include "network/API.h"
#include "Config.h"

App* App::s_instance = nullptr;

App::App()
    : m_window(nullptr)
    , m_renderer(nullptr)
    , m_font(nullptr)
    , m_titleFont(nullptr)
    , m_rootView(nullptr)
    , m_navBar(nullptr)
    , m_btnDiscover(nullptr)
    , m_btnSearch(nullptr)
    , m_btnNowPlaying(nullptr)
    , m_navTitle(nullptr)
    , m_contentArea(nullptr)
    , m_playerBar(nullptr)
    , m_playerCover(nullptr)
    , m_playerSongName(nullptr)
    , m_playerArtist(nullptr)
    , m_btnPrev(nullptr)
    , m_btnPlayPause(nullptr)
    , m_btnNext(nullptr)
    , m_progressBar(nullptr)
    , m_progressFill(nullptr)
    , m_discoverPage(nullptr)
    , m_searchPage(nullptr)
    , m_playlistDetailPage(nullptr)
    , m_nowPlayingPage(nullptr)
    , m_currentPage(PageType::DISCOVER)
    , m_touchedView(nullptr)
    , m_fontPath(FONT_PATH)
{
}

App::~App() {
    cleanup();
}

App* App::getInstance() {
    return s_instance;
}

SDL_Renderer* App::getRenderer() const { return m_renderer; }
TTF_Font* App::getFont() const { return m_font; }
TTF_Font* App::getTitleFont() const { return m_titleFont; }

// ============================================================
// 初始化
// ============================================================

bool App::init(SDL_Window* window, SDL_Renderer* renderer) {
    s_instance = this;
    m_window = window;
    m_renderer = renderer;

    // --- 字体 ---
    m_font = TTF_OpenFont(m_fontPath.c_str(), FONT_BODY_SIZE);
    m_titleFont = TTF_OpenFont(m_fontPath.c_str(), FONT_TITLE_SIZE);

    if (!m_font || !m_titleFont) {
        SDL_Log("[App] Font load failed: %s (path: %s)",
                TTF_GetError(), m_fontPath.c_str());
        // 继续运行，但文字无法渲染
    }

    // --- 网络 ---
    HttpClient::getInstance().init();

    // --- 音频 ---
    AudioPlayer::getInstance().init();

    // --- 根视图 ---
    m_rootView = new UIView();
    m_rootView->setFrame(0, 0, 1280, 720);
    m_rootView->setBackgroundColor(COLOR_BG_WHITE);

    // --- 导航栏 ---
    buildNavigationBar();

    // --- 内容区 ---
    m_contentArea = new UIView();
    m_contentArea->setFrame(NAV_WIDTH, 0, 1280 - NAV_WIDTH, 720 - PLAYER_BAR_HEIGHT);
    m_contentArea->setBackgroundColor(COLOR_BG_WHITE);
    m_rootView->addSubview(m_contentArea);

    // --- 页面 ---
    m_discoverPage = new DiscoverPage();
    m_discoverPage->setFrame(0, 0, m_contentArea->getWidth(), m_contentArea->getHeight());
    m_contentArea->addSubview(m_discoverPage);

    m_searchPage = new SearchPage();
    m_searchPage->setFrame(0, 0, m_contentArea->getWidth(), m_contentArea->getHeight());
    m_searchPage->setHidden(true);
    m_contentArea->addSubview(m_searchPage);

    m_playlistDetailPage = new PlaylistDetailPage();
    m_playlistDetailPage->setFrame(0, 0, m_contentArea->getWidth(), m_contentArea->getHeight());
    m_playlistDetailPage->setHidden(true);
    m_contentArea->addSubview(m_playlistDetailPage);

    m_nowPlayingPage = new NowPlayingPage();
    m_nowPlayingPage->setFrame(0, 0, 1280, 720);
    m_nowPlayingPage->setHidden(true);
    m_rootView->addSubview(m_nowPlayingPage);

    // --- 播放栏 ---
    buildPlayerBar();

    // --- 加载首页数据 ---
    m_discoverPage->loadData();

    SDL_Log("[App] Initialized");
    return true;
}

void App::cleanup() {
    AudioPlayer::getInstance().cleanup();
    HttpClient::getInstance().cleanup();

    if (m_font) TTF_CloseFont(m_font);
    if (m_titleFont) TTF_CloseFont(m_titleFont);

    delete m_rootView;
    m_rootView = nullptr;
}

// ============================================================
// 导航栏构建
// ============================================================

void App::buildNavigationBar() {
    m_navBar = new UIView();
    m_navBar->setFrame(0, 0, NAV_WIDTH, 720);
    m_navBar->setBackgroundColor(COLOR_NAV_BG);
    m_rootView->addSubview(m_navBar);

    // 标题
    m_navTitle = new UILabel();
    m_navTitle->setFrame(SPACING_MD, SPACING_XL, NAV_WIDTH - SPACING_MD * 2, 40);
    m_navTitle->setText("网易云音乐");
    m_navTitle->setFont(m_titleFont);
    m_navTitle->setTextColor(COLOR_NAV_TEXT);
    m_navTitle->setAlignment(UILabel::ALIGN_CENTER);
    m_navBar->addSubview(m_navTitle);

    // 发现按钮
    auto createNavBtn = [&](int y, const std::string& title, PageType page) -> UIButton* {
        UIButton* btn = new UIButton();
        btn->setFrame(SPACING_SM, y, NAV_WIDTH - SPACING_SM * 2, BUTTON_MIN_TOUCH);
        btn->setTitle(title);
        btn->setFont(m_font);
        btn->setFontSize(FONT_NAV_SIZE);
        btn->setTextColor(COLOR_NAV_TEXT);
        btn->setNormalColor({0, 0, 0, 0});  // 透明
        btn->setHighlightedColor({255, 255, 255, 30});
        btn->setSelectedColor({255, 255, 255, 40});
        btn->setCornerRadius(RADIUS_BUTTON);
        btn->setOnClick([this, page]() { navigateTo(page); });
        return btn;
    };

    int startY = 100;
    int spacing = 60;

    m_btnDiscover = createNavBtn(startY, "♪  发现", PageType::DISCOVER);
    m_btnDiscover->setSelected(true);
    m_navBar->addSubview(m_btnDiscover);

    m_btnSearch = createNavBtn(startY + spacing, "🔍  搜索", PageType::SEARCH);
    m_navBar->addSubview(m_btnSearch);

    m_btnNowPlaying = createNavBtn(startY + spacing * 2, "♫  正在播放", PageType::NOW_PLAYING);
    m_navBar->addSubview(m_btnNowPlaying);
}

// ============================================================
// 播放栏构建
// ============================================================

void App::buildPlayerBar() {
    m_playerBar = new UIView();
    m_playerBar->setFrame(0, 720 - PLAYER_BAR_HEIGHT, 1280, PLAYER_BAR_HEIGHT);
    m_playerBar->setBackgroundColor(255, 255, 255, 250);
    m_rootView->addSubview(m_playerBar);

    // 分隔线
    UIView* divider = new UIView();
    divider->setFrame(0, 0, 1280, 1);
    divider->setBackgroundColor(COLOR_DIVIDER);
    m_playerBar->addSubview(divider);

    // 封面
    m_playerCover = new UIImageView();
    m_playerCover->setFrame(SPACING_SM, SPACING_SM, 44, 44);
    m_playerCover->setCornerRadius(4);
    m_playerCover->setPlaceholderColor(COLOR_BG_LIGHT);
    m_playerBar->addSubview(m_playerCover);

    // 歌曲名
    m_playerSongName = new UILabel();
    m_playerSongName->setFrame(64, SPACING_XS, 300, 24);
    m_playerSongName->setText("未在播放");
    m_playerSongName->setFont(m_font);
    m_playerSongName->setFontSize(FONT_BODY_SIZE);
    m_playerSongName->setTextColor(COLOR_TEXT_PRIMARY);
    m_playerBar->addSubview(m_playerSongName);

    // 歌手名
    m_playerArtist = new UILabel();
    m_playerArtist->setFrame(64, 28, 300, 20);
    m_playerArtist->setText("");
    m_playerArtist->setFont(m_font);
    m_playerArtist->setFontSize(FONT_CAPTION_SIZE);
    m_playerArtist->setTextColor(COLOR_TEXT_SECONDARY);
    m_playerBar->addSubview(m_playerArtist);

    // 进度条
    m_progressBar = new UIView();
    m_progressBar->setFrame(0, 0, 1280, 2);
    m_progressBar->setBackgroundColor(COLOR_DIVIDER);
    m_playerBar->addSubview(m_progressBar);

    m_progressFill = new UIView();
    m_progressFill->setFrame(0, 0, 0, 2);
    m_progressFill->setBackgroundColor(COLOR_PRIMARY);
    m_playerBar->addSubview(m_progressFill);

    // 控制按钮
    int btnSize = 44;
    int btnY = (PLAYER_BAR_HEIGHT - btnSize) / 2;
    int centerX = 1280 / 2;

    m_btnPrev = new UIButton();
    m_btnPrev->setFrame(centerX - 100, btnY, btnSize, btnSize);
    m_btnPrev->setTitle("⏮");
    m_btnPrev->setFont(m_font);
    m_btnPrev->setFontSize(22);
    m_btnPrev->setTextColor(COLOR_TEXT_PRIMARY);
    m_btnPrev->setNormalColor({0, 0, 0, 0});
    m_btnPrev->setHighlightedColor(COLOR_BG_LIGHT);
    m_btnPrev->setCornerRadius(RADIUS_BUTTON);
    m_btnPrev->setOnClick([]() { AudioPlayer::getInstance().previous(); });
    m_playerBar->addSubview(m_btnPrev);

    m_btnPlayPause = new UIButton();
    m_btnPlayPause->setFrame(centerX - 28, btnY, btnSize + 12, btnSize);
    m_btnPlayPause->setTitle("▶");
    m_btnPlayPause->setFont(m_font);
    m_btnPlayPause->setFontSize(24);
    m_btnPlayPause->setTextColor(COLOR_PRIMARY);
    m_btnPlayPause->setNormalColor({0, 0, 0, 0});
    m_btnPlayPause->setHighlightedColor(COLOR_BG_LIGHT);
    m_btnPlayPause->setCornerRadius(RADIUS_BUTTON);
    m_btnPlayPause->setOnClick([]() { AudioPlayer::getInstance().togglePlayPause(); });
    m_playerBar->addSubview(m_btnPlayPause);

    m_btnNext = new UIButton();
    m_btnNext->setFrame(centerX + 56, btnY, btnSize, btnSize);
    m_btnNext->setTitle("⏭");
    m_btnNext->setFont(m_font);
    m_btnNext->setFontSize(22);
    m_btnNext->setTextColor(COLOR_TEXT_PRIMARY);
    m_btnNext->setNormalColor({0, 0, 0, 0});
    m_btnNext->setHighlightedColor(COLOR_BG_LIGHT);
    m_btnNext->setCornerRadius(RADIUS_BUTTON);
    m_btnNext->setOnClick([]() { AudioPlayer::getInstance().next(); });
    m_playerBar->addSubview(m_btnNext);

    // 音量按钮（简化：显示在右侧）
    UIButton* volBtn = new UIButton();
    volBtn->setFrame(1280 - 50, btnY, 40, btnSize);
    volBtn->setTitle("🔊");
    volBtn->setFont(m_font);
    volBtn->setFontSize(18);
    volBtn->setTextColor(COLOR_TEXT_PRIMARY);
    volBtn->setNormalColor({0, 0, 0, 0});
    volBtn->setHighlightedColor(COLOR_BG_LIGHT);
    volBtn->setCornerRadius(RADIUS_BUTTON);
    m_playerBar->addSubview(volBtn);

    // 歌曲变化回调
    AudioPlayer::getInstance().setOnSongChanged([this](const Song& song) {
        updatePlayerBar();
    });

    AudioPlayer::getInstance().setOnStateChanged([this](bool playing) {
        m_btnPlayPause->setTitle(playing ? "⏸" : "▶");
    });
}

void App::updatePlayerBar() {
    const Song& song = AudioPlayer::getInstance().getCurrentSong();
    m_playerSongName->setText(song.name.empty() ? "未在播放" : song.name);
    m_playerArtist->setText(song.artistName);

    // TODO: 加载封面图
}

// ============================================================
// 页面导航
// ============================================================

void App::navigateTo(PageType page) {
    // 更新导航按钮选中状态
    m_btnDiscover->setSelected(page == PageType::DISCOVER);
    m_btnSearch->setSelected(page == PageType::SEARCH);
    m_btnNowPlaying->setSelected(page == PageType::NOW_PLAYING);

    // 隐藏所有页面
    m_discoverPage->setHidden(page != PageType::DISCOVER);
    m_searchPage->setHidden(page != PageType::SEARCH);
    m_playlistDetailPage->setHidden(page != PageType::PLAYLIST_DETAIL);
    m_nowPlayingPage->setHidden(page != PageType::NOW_PLAYING);

    // 播放页全屏，隐藏导航栏和播放栏
    bool isFullscreen = (page == PageType::NOW_PLAYING);
    m_navBar->setHidden(isFullscreen);
    m_playerBar->setHidden(isFullscreen);
    m_contentArea->setHidden(isFullscreen);

    m_currentPage = page;

    switch (page) {
        case PageType::DISCOVER:
            m_discoverPage->loadData();
            break;
        case PageType::SEARCH:
            break;
        case PageType::NOW_PLAYING:
            m_nowPlayingPage->refresh();
            break;
        default:
            break;
    }
}

void App::showPlaylistDetail(long long playlistId) {
    m_playlistDetailPage->loadPlaylist(playlistId);
    navigateTo(PageType::PLAYLIST_DETAIL);

    // 更新导航选中态
    m_btnDiscover->setSelected(false);
    m_btnSearch->setSelected(false);

    // 不隐藏导航栏，在详情页显示返回按钮
}

// ============================================================
// 每帧更新
// ============================================================

void App::update(float deltaTime) {
    AudioPlayer::getInstance().update();

    // 更新进度条
    if (AudioPlayer::getInstance().isPlaying()) {
        double progress = AudioPlayer::getInstance().getProgress();
        int fillWidth = (int)(1280 * progress);
        m_progressFill->setFrame(0, 0, fillWidth, 2);
    }
}

void App::render() {
    // 清屏
    SDL_SetRenderDrawColor(m_renderer, 255, 255, 255, 255);
    SDL_RenderClear(m_renderer);

    // 渲染根视图
    SDL_Rect viewport = {0, 0, 1280, 720};
    SDL_RenderSetViewport(m_renderer, &viewport);
    m_rootView->render(m_renderer);

    SDL_RenderPresent(m_renderer);
}

// ============================================================
// 事件处理
// ============================================================

void App::handleEvent(const SDL_Event& event) {
    switch (event.type) {
        case SDL_MOUSEBUTTONDOWN:
            handleTouchDown(event.button.x, event.button.y);
            break;
        case SDL_MOUSEBUTTONUP:
            handleTouchUp(event.button.x, event.button.y);
            break;
        case SDL_MOUSEMOTION:
            if (event.motion.state) {
                handleTouchMove(event.motion.x, event.motion.y);
            }
            break;
        case SDL_CONTROLLERBUTTONDOWN:
            handleControllerButton(event.cbutton);
            break;
        case SDL_KEYDOWN:
            if (event.key.keysym.sym == SDLK_PLUS) {
                // Plus 键退出，需要在 main.cpp 处理
            }
            break;
        default:
            break;
    }
}

void App::handleTouchDown(int x, int y) {
    m_touchedView = m_rootView->hitTest(x, y);
    if (m_touchedView) {
        m_touchedView->onTouchDown(x, y);
    }
}

void App::handleTouchUp(int x, int y) {
    if (m_touchedView) {
        m_touchedView->onTouchUp(x, y);
        m_touchedView = nullptr;
    }
}

void App::handleTouchMove(int x, int y) {
    if (m_touchedView) {
        m_touchedView->onTouchMove(x, y);
    }
}

void App::handleControllerButton(const SDL_ControllerButtonEvent& btn) {
    // 手柄按键映射
    switch (btn.button) {
        case SDL_CONTROLLER_BUTTON_B:
            // B 键返回
            if (m_currentPage == PageType::PLAYLIST_DETAIL ||
                m_currentPage == PageType::NOW_PLAYING) {
                navigateTo(PageType::DISCOVER);
            }
            break;
        case SDL_CONTROLLER_BUTTON_A:
            // A 键确认 — 交给当前选中按钮
            break;
        case SDL_CONTROLLER_BUTTON_DPAD_UP:
            break;
        case SDL_CONTROLLER_BUTTON_DPAD_DOWN:
            break;
        default:
            break;
    }
}
