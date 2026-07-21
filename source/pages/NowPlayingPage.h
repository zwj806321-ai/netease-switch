/**
 * @file NowPlayingPage.h
 * @brief 正在播放页 — 全屏播放界面
 */

#pragma once

#include "../ui/UIView.h"
#include "../ui/UILabel.h"
#include "../ui/UIImageView.h"
#include "../ui/UIButton.h"
#include "../models/Models.h"

class NowPlayingPage : public UIView {
public:
    NowPlayingPage();
    virtual ~NowPlayingPage();

    void refresh();

private:
    void buildUI();
    void updateSongInfo();

    UIImageView* m_coverView;
    UILabel* m_songName;
    UILabel* m_artistName;

    UILabel* m_timeCurrent;
    UILabel* m_timeTotal;
    UIView* m_progressBg;
    UIView* m_progressFill;

    UIButton* m_btnPrev;
    UIButton* m_btnPlayPause;
    UIButton* m_btnNext;
    UIButton* m_btnBack;
};
