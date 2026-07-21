/**
 * @file DiscoverPage.h
 * @brief 发现页 — 推荐歌单网格
 */

#pragma once

#include "../ui/UIView.h"
#include "../ui/UIScrollView.h"
#include "../ui/UILabel.h"
#include "../ui/UIImageView.h"
#include "../models/Models.h"
#include <vector>

class DiscoverPage : public UIView {
public:
    DiscoverPage();
    virtual ~DiscoverPage();

    void loadData();

private:
    void buildUI();
    void clearCards();
    void addPlaylistCard(const Playlist& playlist, int col, int row);

    UIScrollView* m_scrollView;
    UILabel* m_title;
    UILabel* m_loadingLabel;
    std::vector<Playlist> m_playlists;
    bool m_loaded;
};
