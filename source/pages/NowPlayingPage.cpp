/**
 * @file NowPlayingPage.cpp
 * @brief 正在播放页实现
 */

#include "NowPlayingPage.h"
#include "../ui/Theme.h"
#include "../App.h"
#include "../player/AudioPlayer.h"
#include <cmath>

NowPlayingPage::NowPlayingPage()
    : UIView()
    , m_coverView(nullptr)
    , m_songName(nullptr)
    , m_artistName(nullptr)
    , m_timeCurrent(nullptr)
    , m_timeTotal(nullptr)
    , m_progressBg(nullptr)
    , m_progressFill(nullptr)
    , m_btnPrev(nullptr)
    , m_btnPlayPause(nullptr)
    , m_btnNext(nullptr)
    , m_btnBack(nullptr)
{
    buildUI();
}

NowPlayingPage::~NowPlayingPage() {
}

void NowPlayingPage::buildUI() {
    setBackgroundColor(COLOR_BG_WHITE);

    // 返回按钮
    m_btnBack = new UIButton();
    m_btnBack->setFrame(SPACING_MD, SPACING_LG, 60, 40);
    m_btnBack->setTitle("← 返回");
    m_btnBack->setFont(App::getInstance()->getFont());
    m_btnBack->setFontSize(FONT_CAPTION_SIZE);
    m_btnBack->setTextColor(COLOR_PRIMARY);
    m_btnBack->setNormalColor({0, 0, 0, 0});
    m_btnBack->setHighlightedColor(COLOR_BG_LIGHT);
    m_btnBack->setCornerRadius(RADIUS_BUTTON);
    m_btnBack->setOnClick([]() {
        App::getInstance()->navigateTo(PageType::DISCOVER);
    });
    addSubview(m_btnBack);

    // 封面（大）
    m_coverView = new UIImageView();
    m_coverView->setFrame(320, 80, 640, 360);
    m_coverView->setCornerRadius(RADIUS_CARD);
    m_coverView->setPlaceholderColor(COLOR_BG_LIGHT);
    m_coverView->setContentMode(UIImageView::MODE_ASPECT_FIT);
    addSubview(m_coverView);

    // 歌曲名
    m_songName = new UILabel();
    m_songName->setFrame(SPACING_XL, 460, 1280 - SPACING_XL * 2, 36);
    m_songName->setText("未在播放");
    m_songName->setFont(App::getInstance()->getTitleFont());
    m_songName->setFontSize(FONT_TITLE_SIZE);
    m_songName->setTextColor(COLOR_TEXT_PRIMARY);
    m_songName->setAlignment(UILabel::ALIGN_CENTER);
    addSubview(m_songName);

    // 歌手
    m_artistName = new UILabel();
    m_artistName->setFrame(SPACING_XL, 500, 1280 - SPACING_XL * 2, 24);
    m_artistName->setText("");
    m_artistName->setFont(App::getInstance()->getFont());
    m_artistName->setFontSize(FONT_CAPTION_SIZE);
    m_artistName->setTextColor(COLOR_TEXT_SECONDARY);
    m_artistName->setAlignment(UILabel::ALIGN_CENTER);
    addSubview(m_artistName);

    // 进度条
    int progY = 540;
    int progW = 900;
    int progX = (1280 - progW) / 2;

    m_timeCurrent = new UILabel();
    m_timeCurrent->setFrame(progX - 60, progY, 50, 20);
    m_timeCurrent->setText("00:00");
    m_timeCurrent->setFont(App::getInstance()->getFont());
    m_timeCurrent->setFontSize(FONT_CAPTION_SIZE);
    m_timeCurrent->setTextColor(COLOR_TEXT_SECONDARY);
    m_timeCurrent->setAlignment(UILabel::ALIGN_RIGHT);
    addSubview(m_timeCurrent);

    m_progressBg = new UIView();
    m_progressBg->setFrame(progX, progY + 7, progW, 6);
    m_progressBg->setBackgroundColor(COLOR_DIVIDER);
    m_progressBg->setCornerRadius(RADIUS_PROGRESS);
    addSubview(m_progressBg);

    m_progressFill = new UIView();
    m_progressFill->setFrame(progX, progY + 7, 0, 6);
    m_progressFill->setBackgroundColor(COLOR_PRIMARY);
    m_progressFill->setCornerRadius(RADIUS_PROGRESS);
    addSubview(m_progressFill);

    m_timeTotal = new UILabel();
    m_timeTotal->setFrame(progX + progW + 10, progY, 50, 20);
    m_timeTotal->setText("00:00");
    m_timeTotal->setFont(App::getInstance()->getFont());
    m_timeTotal->setFontSize(FONT_CAPTION_SIZE);
    m_timeTotal->setTextColor(COLOR_TEXT_SECONDARY);
    addSubview(m_timeTotal);

    // 控制按钮
    int btnY = 600;
    int centerX = 1280 / 2;
    int btnSize = 48;

    m_btnPrev = new UIButton();
    m_btnPrev->setFrame(centerX - 120, btnY, btnSize, btnSize);
    m_btnPrev->setTitle("⏮");
    m_btnPrev->setFont(App::getInstance()->getFont());
    m_btnPrev->setFontSize(28);
    m_btnPrev->setTextColor(COLOR_TEXT_PRIMARY);
    m_btnPrev->setNormalColor({0, 0, 0, 0});
    m_btnPrev->setHighlightedColor(COLOR_BG_LIGHT);
    m_btnPrev->setCornerRadius(btnSize / 2);
    m_btnPrev->setOnClick([]() { AudioPlayer::getInstance().previous(); });
    addSubview(m_btnPrev);

    m_btnPlayPause = new UIButton();
    m_btnPlayPause->setFrame(centerX - 32, btnY - 8, 64, 64);
    m_btnPlayPause->setTitle("▶");
    m_btnPlayPause->setFont(App::getInstance()->getTitleFont());
    m_btnPlayPause->setFontSize(36);
    m_btnPlayPause->setTextColor(COLOR_PRIMARY);
    m_btnPlayPause->setNormalColor(COLOR_BG_LIGHT);
    m_btnPlayPause->setHighlightedColor({220, 220, 220, 255});
    m_btnPlayPause->setCornerRadius(32);
    m_btnPlayPause->setOnClick([]() { AudioPlayer::getInstance().togglePlayPause(); });
    addSubview(m_btnPlayPause);

    m_btnNext = new UIButton();
    m_btnNext->setFrame(centerX + 72, btnY, btnSize, btnSize);
    m_btnNext->setTitle("⏭");
    m_btnNext->setFont(App::getInstance()->getFont());
    m_btnNext->setFontSize(28);
    m_btnNext->setTextColor(COLOR_TEXT_PRIMARY);
    m_btnNext->setNormalColor({0, 0, 0, 0});
    m_btnNext->setHighlightedColor(COLOR_BG_LIGHT);
    m_btnNext->setCornerRadius(btnSize / 2);
    m_btnNext->setOnClick([]() { AudioPlayer::getInstance().next(); });
    addSubview(m_btnNext);

    // 状态监听
    AudioPlayer::getInstance().setOnSongChanged([this](const Song&) {
        updateSongInfo();
    });

    AudioPlayer::getInstance().setOnStateChanged([this](bool playing) {
        m_btnPlayPause->setTitle(playing ? "⏸" : "▶");
    });
}

void NowPlayingPage::updateSongInfo() {
    const Song& song = AudioPlayer::getInstance().getCurrentSong();
    m_songName->setText(song.name.empty() ? "未在播放" : song.name);
    m_artistName->setText(song.artistName);
}

void NowPlayingPage::refresh() {
    updateSongInfo();
    m_btnPlayPause->setTitle(AudioPlayer::getInstance().isPlaying() ? "⏸" : "▶");
}
