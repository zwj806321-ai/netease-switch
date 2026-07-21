/**
 * @file PlaylistDetailPage.h
 * @brief 歌单详情页 — 歌曲列表
 */

#pragma once

#include "../ui/UIView.h"
#include "../ui/UIScrollView.h"
#include "../ui/UILabel.h"
#include "../ui/UIImageView.h"
#include "../models/Models.h"

class PlaylistDetailPage : public UIView {
public:
    PlaylistDetailPage();
    virtual ~PlaylistDetailPage();

    void loadPlaylist(long long playlistId);

private:
    void buildUI();
    void displayPlaylist(const Playlist& playlist);

    UIScrollView* m_scrollView;
    UILabel* m_loadingLabel;
    UIView* m_headerView;
    UIImageView* m_coverView;
    UILabel* m_titleLabel;
    UILabel* m_infoLabel;
};
