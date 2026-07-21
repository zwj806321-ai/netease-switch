/**
 * @file UIScrollView.h
 * @brief 可滚动容器 — 支持触屏滑动和惯性滚动
 */

#pragma once

#include "UIView.h"

class UIScrollView : public UIView {
public:
    UIScrollView();
    virtual ~UIScrollView();

    // --- 内容 ---
    void setContentSize(int width, int height);
    int getContentWidth() const;
    int getContentHeight() const;

    // --- 滚动 ---
    void setContentOffset(int x, int y);
    int getContentOffsetX() const;
    int getContentOffsetY() const;
    void scrollToTop();
    void scrollToBottom();

    // --- 惯性 ---
    void setScrollEnabled(bool enabled);
    bool isScrollEnabled() const;
    void setDecelerationRate(float rate);  // 0.9 ~ 1.0

    // --- 指示器 ---
    void setShowScrollIndicator(bool show);

    // --- 触摸 ---
    virtual bool onTouchDown(int x, int y) override;
    virtual bool onTouchMove(int x, int y) override;
    virtual bool onTouchUp(int x, int y) override;

    // --- 渲染 ---
    virtual void render(SDL_Renderer* renderer) override;

    // 每帧更新（惯性滚动）
    void update(float deltaTime);

private:
    int m_contentWidth;
    int m_contentHeight;
    int m_offsetX;
    int m_offsetY;
    int m_maxOffsetY;
    int m_maxOffsetX;

    bool m_scrollEnabled;
    float m_decelerationRate;
    bool m_showIndicator;

    // 触摸状态
    bool m_isDragging;
    int m_touchStartX;
    int m_touchStartY;
    int m_lastTouchX;
    int m_lastTouchY;

    // 惯性速度
    float m_velocityX;
    float m_velocityY;
    static constexpr float MIN_VELOCITY = 5.0f;
};
