/**
 * @file SearchPage.cpp
 * @brief 搜索页实现
 */

#include "SearchPage.h"
#include "../ui/Theme.h"
#include "../network/API.h"
#include "../App.h"
#include "../player/AudioPlayer.h"

SearchPage::SearchPage()
    : UIView()
    , m_searchBar(nullptr)
    , m_searchPlaceholder(nullptr)
    , m_hintLabel(nullptr)
    , m_resultList(nullptr)
    , m_searchActive(false)
{
    buildUI();
}

SearchPage::~SearchPage() {
}

void SearchPage::buildUI() {
    setBackgroundColor(COLOR_BG_WHITE);

    // 标题
    UILabel* title = new UILabel();
    title->setFrame(SPACING_MD, SPACING_LG, m_frame.w - SPACING_MD * 2, 40);
    title->setText("搜索");
    title->setFont(App::getInstance()->getTitleFont());
    title->setFontSize(FONT_TITLE_SIZE);
    title->setTextColor(COLOR_TEXT_PRIMARY);
    addSubview(title);

    // 搜索栏（简化版：点击后通过手柄输入或虚拟键盘）
    m_searchBar = new UIView();
    m_searchBar->setFrame(SPACING_MD, 80, m_frame.w - SPACING_MD * 2, 44);
    m_searchBar->setBackgroundColor(COLOR_BG_LIGHT);
    m_searchBar->setCornerRadius(RADIUS_BUTTON);
    addSubview(m_searchBar);

    m_searchPlaceholder = new UILabel();
    m_searchPlaceholder->setFrame(SPACING_MD, 0, m_searchBar->getWidth() - SPACING_MD * 2, 44);
    m_searchPlaceholder->setText("   搜索歌曲、歌手...");
    m_searchPlaceholder->setFont(App::getInstance()->getFont());
    m_searchPlaceholder->setFontSize(FONT_BODY_SIZE);
    m_searchPlaceholder->setTextColor(COLOR_TEXT_SECONDARY);
    m_searchBar->addSubview(m_searchPlaceholder);

    // 提示文字
    m_hintLabel = new UILabel();
    m_hintLabel->setFrame(SPACING_MD, 160, m_frame.w - SPACING_MD * 2, 30);
    m_hintLabel->setText("在下方输入关键词搜索（后续版本将支持触屏键盘）");
    m_hintLabel->setFont(App::getInstance()->getFont());
    m_hintLabel->setFontSize(FONT_CAPTION_SIZE);
    m_hintLabel->setTextColor(COLOR_TEXT_SECONDARY);
    m_hintLabel->setAlignment(UILabel::ALIGN_CENTER);
    addSubview(m_hintLabel);

    // 简化搜索入口：几个预设搜索词
    const char* presets[] = {"华语流行", "周杰伦", "欧美经典", "影视原声", "民谣"};
    int presetY = 210;
    for (int i = 0; i < 5; i++) {
        UIButton* btn = new UIButton();
        btn->setFrame(SPACING_MD, presetY + i * 50, m_frame.w - SPACING_MD * 2, 40);
        btn->setTitle(std::string("  ") + presets[i]);
        btn->setFont(App::getInstance()->getFont());
        btn->setFontSize(FONT_BODY_SIZE);
        btn->setTextColor(COLOR_TEXT_PRIMARY);
        btn->setNormalColor(COLOR_BG_LIGHT);
        btn->setHighlightedColor({220, 220, 220, 255});
        btn->setCornerRadius(RADIUS_BUTTON);
        btn->getLabel()->setAlignment(UILabel::ALIGN_LEFT);
        std::string kw = presets[i];
        btn->setOnClick([this, kw]() { performSearch(kw); });
        addSubview(btn);
    }

    // 结果列表
    m_resultList = new UIScrollView();
    m_resultList->setFrame(0, 140, m_frame.w, m_frame.h - 140);
    m_resultList->setBackgroundColor(COLOR_BG_WHITE);
    m_resultList->setHidden(true);
    addSubview(m_resultList);
}

void SearchPage::performSearch(const std::string& keywords) {
    m_searchText = keywords;
    m_searchPlaceholder->setText("   搜索: " + keywords + "...");

    SearchResult result;
    if (API::search(keywords, 20, result)) {
        displayResults(result);
    } else {
        m_hintLabel->setText("搜索失败，请检查网络");
    }
}

void SearchPage::displayResults(const SearchResult& result) {
    // 清空旧结果
    auto& children = m_resultList->getSubviews();
    for (UIView* child : children) delete child;
    children.clear();

    m_hintLabel->setHidden(true);
    m_resultList->setHidden(false);

    if (result.songs.empty()) {
        UILabel* empty = new UILabel();
        empty->setFrame(SPACING_MD, 20, m_resultList->getWidth() - SPACING_MD * 2, 30);
        empty->setText("未找到相关歌曲");
        empty->setFont(App::getInstance()->getFont());
        empty->setTextColor(COLOR_TEXT_SECONDARY);
        empty->setAlignment(UILabel::ALIGN_CENTER);
        m_resultList->addSubview(empty);
        m_resultList->setContentSize(m_resultList->getWidth(), 100);
        return;
    }

    int rowH = SONG_ROW_HEIGHT;
    for (size_t i = 0; i < result.songs.size(); i++) {
        const Song& song = result.songs[i];
        int y = (int)i * rowH;

        UIButton* row = new UIButton();
        row->setFrame(0, y, m_resultList->getWidth(), rowH);
        row->setNormalColor(COLOR_BG_WHITE);
        row->setHighlightedColor(COLOR_BG_LIGHT);
        row->setCornerRadius(0);
        row->setOnClick([song]() {
            std::vector<Song> list = {song};
            AudioPlayer::getInstance().setPlaylist(list, 0);
        });
        m_resultList->addSubview(row);

        // 封面缩略图
        UIImageView* thb = new UIImageView();
        thb->setFrame(SPACING_MD, SPACING_XS, 40, 40);
        thb->setCornerRadius(4);
        thb->setPlaceholderColor(COLOR_DIVIDER);
        row->addSubview(thb);

        // 歌名
        UILabel* sn = new UILabel();
        sn->setFrame(64, SPACING_SM, m_resultList->getWidth() - 120, 20);
        sn->setText(song.name);
        sn->setFont(App::getInstance()->getFont());
        sn->setFontSize(FONT_BODY_SIZE);
        sn->setTextColor(COLOR_TEXT_PRIMARY);
        row->addSubview(sn);

        // 歌手
        UILabel* art = new UILabel();
        art->setFrame(64, 30, m_resultList->getWidth() - 120, 16);
        art->setText(song.artistName);
        art->setFont(App::getInstance()->getFont());
        art->setFontSize(FONT_CAPTION_SIZE);
        art->setTextColor(COLOR_TEXT_SECONDARY);
        row->addSubview(art);

        // 时长
        UILabel* dur = new UILabel();
        dur->setFrame(m_resultList->getWidth() - 60, 10, 50, 20);
        dur->setText(song.getDurationString());
        dur->setFont(App::getInstance()->getFont());
        dur->setFontSize(FONT_CAPTION_SIZE);
        dur->setTextColor(COLOR_TEXT_SECONDARY);
        dur->setAlignment(UILabel::ALIGN_RIGHT);
        row->addSubview(dur);
    }

    m_resultList->setContentSize(m_resultList->getWidth(),
                                  (int)result.songs.size() * rowH);
}
