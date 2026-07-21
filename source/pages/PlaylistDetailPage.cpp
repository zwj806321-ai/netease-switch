/**
 * @file PlaylistDetailPage.cpp
 * @brief 歌单详情页实现
 */

#include "PlaylistDetailPage.h"
#include "../ui/Theme.h"
#include "../ui/UIButton.h"
#include "../network/API.h"
#include "../App.h"
#include "../player/AudioPlayer.h"

PlaylistDetailPage::PlaylistDetailPage()
    : UIView()
    , m_scrollView(nullptr)
    , m_loadingLabel(nullptr)
    , m_headerView(nullptr)
    , m_coverView(nullptr)
    , m_titleLabel(nullptr)
    , m_infoLabel(nullptr)
{
    buildUI();
}

PlaylistDetailPage::~PlaylistDetailPage() {
}

void PlaylistDetailPage::buildUI() {
    setBackgroundColor(COLOR_BG_WHITE);

    m_loadingLabel = new UILabel();
    m_loadingLabel->setFrame(SPACING_MD, SPACING_LG, m_frame.w - SPACING_MD * 2, 30);
    m_loadingLabel->setText("加载中...");
    m_loadingLabel->setFont(App::getInstance()->getFont());
    m_loadingLabel->setTextColor(COLOR_TEXT_SECONDARY);
    m_loadingLabel->setAlignment(UILabel::ALIGN_CENTER);
    addSubview(m_loadingLabel);

    m_scrollView = new UIScrollView();
    m_scrollView->setFrame(0, 0, m_frame.w, m_frame.h);
    m_scrollView->setBackgroundColor(COLOR_BG_WHITE);
    m_scrollView->setHidden(true);
    addSubview(m_scrollView);
}

void PlaylistDetailPage::loadPlaylist(long long playlistId) {
    m_scrollView->setHidden(true);
    m_loadingLabel->setHidden(false);
    m_loadingLabel->setText("加载中...");

    Playlist playlist;
    if (API::getPlaylistDetail(playlistId, playlist)) {
        displayPlaylist(playlist);
        m_loadingLabel->setHidden(true);
        m_scrollView->setHidden(false);
    } else {
        m_loadingLabel->setText("加载失败");
    }
}

void PlaylistDetailPage::displayPlaylist(const Playlist& playlist) {
    // 清空
    auto& children = m_scrollView->getSubviews();
    for (UIView* child : children) delete child;
    children.clear();

    int y = SPACING_MD;

    // 返回按钮
    UIButton* backBtn = new UIButton();
    backBtn->setFrame(SPACING_MD, y, 60, BUTTON_MIN_TOUCH);
    backBtn->setTitle("← 返回");
    backBtn->setFont(App::getInstance()->getFont());
    backBtn->setFontSize(FONT_CAPTION_SIZE);
    backBtn->setTextColor(COLOR_PRIMARY);
    backBtn->setNormalColor({0, 0, 0, 0});
    backBtn->setHighlightedColor(COLOR_BG_LIGHT);
    backBtn->setCornerRadius(RADIUS_BUTTON);
    backBtn->setOnClick([]() {
        App::getInstance()->navigateTo(PageType::DISCOVER);
    });
    m_scrollView->addSubview(backBtn);

    y += BUTTON_MIN_TOUCH + SPACING_SM;

    // 封面
    UIImageView* cover = new UIImageView();
    cover->setFrame(SPACING_MD, y, 160, 160);
    cover->setCornerRadius(RADIUS_CARD);
    cover->setPlaceholderColor(COLOR_BG_LIGHT);
    m_scrollView->addSubview(cover);

    // 标题
    UILabel* title = new UILabel();
    title->setFrame(SPACING_MD + 160 + SPACING_MD, y, m_frame.w - 200 - SPACING_MD * 2, 36);
    title->setText(playlist.name);
    title->setFont(App::getInstance()->getTitleFont());
    title->setFontSize(FONT_SUBTITLE_SIZE);
    title->setTextColor(COLOR_TEXT_PRIMARY);
    title->setMaxLines(2);
    m_scrollView->addSubview(title);

    // 播放量
    UILabel* count = new UILabel();
    count->setFrame(SPACING_MD + 160 + SPACING_MD, y + 44, 200, 20);
    count->setText(playlist.getPlayCountString() + " 次播放 · " +
                   std::to_string(playlist.songs.size()) + " 首");
    count->setFont(App::getInstance()->getFont());
    count->setFontSize(FONT_CAPTION_SIZE);
    count->setTextColor(COLOR_TEXT_SECONDARY);
    m_scrollView->addSubview(count);

    // 播放全部按钮
    UIButton* playAllBtn = new UIButton();
    playAllBtn->setFrame(SPACING_MD + 160 + SPACING_MD, y + 80, 120, 36);
    playAllBtn->setTitle("▶ 播放全部");
    playAllBtn->setFont(App::getInstance()->getFont());
    playAllBtn->setFontSize(FONT_BODY_SIZE);
    playAllBtn->setTextColor(COLOR_NAV_TEXT);
    playAllBtn->setCornerRadius(RADIUS_BUTTON);
    playAllBtn->setOnClick([playlist]() {
        if (!playlist.songs.empty()) {
            AudioPlayer::getInstance().setPlaylist(playlist.songs, 0);
        }
    });
    m_scrollView->addSubview(playAllBtn);

    y += 180;

    // 歌曲列表
    int rowH = SONG_ROW_HEIGHT;
    for (size_t i = 0; i < playlist.songs.size(); i++) {
        const Song& song = playlist.songs[i];
        int ry = y + (int)i * rowH;

        // 序号
        char idx[8];
        snprintf(idx, sizeof(idx), "%02zu", i + 1);

        UILabel* index = new UILabel();
        index->setFrame(SPACING_MD, ry + (rowH - 20) / 2, 30, 20);
        index->setText(idx);
        index->setFont(App::getInstance()->getFont());
        index->setFontSize(FONT_CAPTION_SIZE);
        index->setTextColor(COLOR_TEXT_SECONDARY);
        m_scrollView->addSubview(index);

        // 歌曲信息行
        UIButton* songRow = new UIButton();
        songRow->setFrame(0, ry, m_scrollView->getWidth(), rowH);
        songRow->setNormalColor({0, 0, 0, 0});
        songRow->setHighlightedColor(COLOR_BG_LIGHT);
        songRow->setCornerRadius(0);
        songRow->setOnClick([this, playlist, i]() {
            AudioPlayer::getInstance().setPlaylist(playlist.songs, (int)i);
        });
        m_scrollView->addSubview(songRow);

        UILabel* sn = new UILabel();
        sn->setFrame(48, ry + 6, m_frame.w - 120, 22);
        sn->setText(song.name);
        sn->setFont(App::getInstance()->getFont());
        sn->setFontSize(FONT_BODY_SIZE);
        sn->setTextColor(COLOR_TEXT_PRIMARY);
        m_scrollView->addSubview(sn);

        UILabel* art = new UILabel();
        art->setFrame(48, ry + 30, m_frame.w - 120, 18);
        art->setText(song.artistName + " · " + song.albumName);
        art->setFont(App::getInstance()->getFont());
        art->setFontSize(FONT_CAPTION_SIZE);
        art->setTextColor(COLOR_TEXT_SECONDARY);
        m_scrollView->addSubview(art);

        UILabel* dur = new UILabel();
        dur->setFrame(m_frame.w - 70, ry + (rowH - 20) / 2, 55, 20);
        dur->setText(song.getDurationString());
        dur->setFont(App::getInstance()->getFont());
        dur->setFontSize(FONT_CAPTION_SIZE);
        dur->setTextColor(COLOR_TEXT_SECONDARY);
        dur->setAlignment(UILabel::ALIGN_RIGHT);
        m_scrollView->addSubview(dur);
    }

    int totalH = y + (int)playlist.songs.size() * rowH + PLAYER_BAR_HEIGHT;
    m_scrollView->setContentSize(m_frame.w, totalH);
}
