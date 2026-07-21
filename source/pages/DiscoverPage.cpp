/**
 * @file DiscoverPage.cpp
 * @brief 发现页实现
 */

#include "DiscoverPage.h"
#include "../ui/Theme.h"
#include "../ui/UIButton.h"
#include "../network/API.h"
#include "../App.h"

DiscoverPage::DiscoverPage()
    : UIView()
    , m_scrollView(nullptr)
    , m_title(nullptr)
    , m_loadingLabel(nullptr)
    , m_loaded(false)
{
    buildUI();
}

DiscoverPage::~DiscoverPage() {
    // 子视图由 UIView 析构管理
}

void DiscoverPage::buildUI() {
    setBackgroundColor(COLOR_BG_WHITE);

    // 标题
    m_title = new UILabel();
    m_title->setFrame(SPACING_MD, SPACING_LG, m_frame.w - SPACING_MD * 2, 40);
    m_title->setText("推荐歌单");
    m_title->setFont(App::getInstance()->getTitleFont());
    m_title->setFontSize(FONT_TITLE_SIZE);
    m_title->setTextColor(COLOR_TEXT_PRIMARY);
    addSubview(m_title);

    // 加载中
    m_loadingLabel = new UILabel();
    m_loadingLabel->setFrame(SPACING_MD, 80, m_frame.w - SPACING_MD * 2, 30);
    m_loadingLabel->setText("加载中...");
    m_loadingLabel->setFont(App::getInstance()->getFont());
    m_loadingLabel->setFontSize(FONT_CAPTION_SIZE);
    m_loadingLabel->setTextColor(COLOR_TEXT_SECONDARY);
    m_loadingLabel->setAlignment(UILabel::ALIGN_CENTER);
    addSubview(m_loadingLabel);

    // 滚动区域
    m_scrollView = new UIScrollView();
    m_scrollView->setFrame(0, 80, m_frame.w, m_frame.h - 80);
    m_scrollView->setBackgroundColor(COLOR_BG_WHITE);
    addSubview(m_scrollView);
}

void DiscoverPage::loadData() {
    if (m_loaded) return;

    m_loadingLabel->setHidden(false);
    m_loadingLabel->setText("加载中...");

    std::vector<Playlist> playlists;
    if (API::getRecommendedPlaylists(20, playlists)) {
        m_playlists = playlists;
        clearCards();

        // 计算网格布局
        int cols = 3;
        int cardW = CARD_WIDTH;
        int cardH = CARD_HEIGHT;
        int padding = SPACING_MD;
        int totalW = m_scrollView->getWidth();

        // 网格总宽度
        int gridW = cols * cardW + (cols - 1) * padding;
        int startX = (totalW - gridW) / 2;

        for (size_t i = 0; i < m_playlists.size(); i++) {
            int col = (int)i % cols;
            int row = (int)i / cols;
            addPlaylistCard(m_playlists[i], col, row);
        }

        int totalRows = ((int)m_playlists.size() + cols - 1) / cols;
        int contentH = totalRows * (cardH + padding) + padding;
        m_scrollView->setContentSize(totalW, contentH);

        m_loadingLabel->setHidden(true);
        m_loaded = true;
    } else {
        m_loadingLabel->setText("加载失败，请检查网络");
    }
}

void DiscoverPage::clearCards() {
    // 移除所有卡片（保留 scrollView）
    auto& children = m_scrollView->getSubviews();
    for (UIView* child : children) {
        delete child;
    }
    children.clear();
}

void DiscoverPage::addPlaylistCard(const Playlist& playlist, int col, int row) {
    int cardW = CARD_WIDTH;
    int cardH = CARD_HEIGHT;
    int padding = SPACING_MD;
    int totalW = m_scrollView->getWidth();
    int cols = 3;
    int gridW = cols * cardW + (cols - 1) * padding;
    int startX = (totalW - gridW) / 2;

    int x = startX + col * (cardW + padding);
    int y = padding + row * (cardH + padding);

    // 卡片容器
    UIView* card = new UIView();
    card->setFrame(x, y, cardW, cardH);
    card->setCornerRadius(RADIUS_CARD);
    card->setBackgroundColor(COLOR_BG_WHITE);
    m_scrollView->addSubview(card);

    // 封面
    UIImageView* cover = new UIImageView();
    cover->setFrame(0, 0, cardW, CARD_COVER_SIZE);
    cover->setCornerRadius(RADIUS_CARD);
    cover->setPlaceholderColor(COLOR_BG_LIGHT);
    // TODO: 异步加载封面
    card->addSubview(cover);

    // 歌单名
    UILabel* name = new UILabel();
    name->setFrame(SPACING_XS, CARD_COVER_SIZE + SPACING_SM,
                   cardW - SPACING_XS * 2, 24);
    name->setText(playlist.name);
    name->setFont(App::getInstance()->getFont());
    name->setFontSize(FONT_BODY_SIZE);
    name->setTextColor(COLOR_TEXT_PRIMARY);
    name->setMaxLines(2);
    card->addSubview(name);

    // 播放量
    UILabel* count = new UILabel();
    count->setFrame(SPACING_XS, CARD_COVER_SIZE + SPACING_SM + 26,
                    cardW - SPACING_XS * 2, 18);
    count->setText(playlist.getPlayCountString() + " 次播放");
    count->setFont(App::getInstance()->getFont());
    count->setFontSize(FONT_CAPTION_SIZE);
    count->setTextColor(COLOR_TEXT_SECONDARY);
    card->addSubview(count);

    // 点击事件（盖一个透明按钮）
    UIButton* clickArea = new UIButton();
    clickArea->setFrame(0, 0, cardW, cardH);
    clickArea->setNormalColor({0, 0, 0, 0});
    clickArea->setHighlightedColor({0, 0, 0, 10});
    clickArea->setCornerRadius(RADIUS_CARD);
    clickArea->setOnClick([playlist]() {
        App::getInstance()->showPlaylistDetail(playlist.id);
    });
    card->addSubview(clickArea);
}
