/**
 * @file UIScrollView.cpp
 * @brief UIScrollView 可滚动容器实现
 */

#include "UIScrollView.h"
#include "Theme.h"
#include <algorithm>
#include <cmath>

UIScrollView::UIScrollView()
    : UIView()
    , m_contentWidth(0)
    , m_contentHeight(0)
    , m_offsetX(0)
    , m_offsetY(0)
    , m_maxOffsetY(0)
    , m_maxOffsetX(0)
    , m_scrollEnabled(true)
    , m_decelerationRate(0.95f)
    , m_showIndicator(true)
    , m_isDragging(false)
    , m_touchStartX(0)
    , m_touchStartY(0)
    , m_lastTouchX(0)
    , m_lastTouchY(0)
    , m_velocityX(0.0f)
    , m_velocityY(0.0f)
{
    m_backgroundColor = COLOR_BG_WHITE;
}

UIScrollView::~UIScrollView() {
}

void UIScrollView::setContentSize(int width, int height) {
    m_contentWidth = width;
    m_contentHeight = height;
    m_maxOffsetX = std::max(0, m_contentWidth - m_frame.w);
    m_maxOffsetY = std::max(0, m_contentHeight - m_frame.h);

    // 修正当前偏移
    m_offsetX = std::max(0, std::min(m_offsetX, m_maxOffsetX));
    m_offsetY = std::max(0, std::min(m_offsetY, m_maxOffsetY));
    setNeedsDisplay();
}

int UIScrollView::getContentWidth() const  { return m_contentWidth; }
int UIScrollView::getContentHeight() const { return m_contentHeight; }

void UIScrollView::setContentOffset(int x, int y) {
    m_offsetX = std::max(0, std::min(x, m_maxOffsetX));
    m_offsetY = std::max(0, std::min(y, m_maxOffsetY));
    setNeedsDisplay();
}

int UIScrollView::getContentOffsetX() const { return m_offsetX; }
int UIScrollView::getContentOffsetY() const { return m_offsetY; }

void UIScrollView::scrollToTop() {
    m_offsetY = 0;
    m_velocityY = 0;
    setNeedsDisplay();
}

void UIScrollView::scrollToBottom() {
    m_offsetY = m_maxOffsetY;
    m_velocityY = 0;
    setNeedsDisplay();
}

void UIScrollView::setScrollEnabled(bool enabled) {
    m_scrollEnabled = enabled;
}

bool UIScrollView::isScrollEnabled() const {
    return m_scrollEnabled;
}

void UIScrollView::setDecelerationRate(float rate) {
    m_decelerationRate = std::max(0.9f, std::min(0.999f, rate));
}

void UIScrollView::setShowScrollIndicator(bool show) {
    m_showIndicator = show;
}

// --- 触摸 ---

bool UIScrollView::onTouchDown(int x, int y) {
    if (!m_scrollEnabled) return false;

    m_isDragging = true;
    m_touchStartX = x;
    m_touchStartY = y;
    m_lastTouchX = x;
    m_lastTouchY = y;
    m_velocityX = 0;
    m_velocityY = 0;
    return true;
}

bool UIScrollView::onTouchMove(int x, int y) {
    if (!m_isDragging) return false;

    int dx = m_lastTouchX - x;
    int dy = m_lastTouchY - y;

    m_offsetX = std::max(0, std::min(m_offsetX + dx, m_maxOffsetX));
    m_offsetY = std::max(0, std::min(m_offsetY + dy, m_maxOffsetY));

    m_velocityX = (float)dx;
    m_velocityY = (float)dy;

    m_lastTouchX = x;
    m_lastTouchY = y;
    setNeedsDisplay();
    return true;
}

bool UIScrollView::onTouchUp(int /*x*/, int /*y*/) {
    m_isDragging = false;
    return true;
}

// --- 渲染 ---

void UIScrollView::render(SDL_Renderer* renderer) {
    if (m_hidden || m_alpha < 0.01f) return;

    // 裁剪区域
    SDL_Rect viewport;
    SDL_RenderGetViewport(renderer, &viewport);

    SDL_Rect clipRect = {
        viewport.x,
        viewport.y,
        m_frame.w,
        m_frame.h
    };
    SDL_RenderSetClipRect(renderer, &clipRect);

    // 背景
    UIView::render(renderer);

    // 子视图（偏移）
    for (UIView* child : m_subviews) {
        if (!child->m_hidden) {
            SDL_Rect childViewport = {
                viewport.x + child->m_frame.x - m_offsetX,
                viewport.y + child->m_frame.y - m_offsetY,
                child->m_frame.w,
                child->m_frame.h
            };
            SDL_RenderSetViewport(renderer, &childViewport);
            child->render(renderer);
        }
    }

    SDL_RenderSetViewport(renderer, &viewport);

    // 滚动指示器
    if (m_showIndicator && m_maxOffsetY > 0) {
        float ratio = (float)m_frame.h / m_contentHeight;
        int indicatorH = std::max(20, (int)(m_frame.h * ratio));
        int indicatorY = (int)((float)m_offsetY / m_maxOffsetY * (m_frame.h - indicatorH));

        SDL_SetRenderDrawColor(renderer, 180, 180, 180, 150);
        SDL_Rect indicator = {
            m_frame.w - 4,
            indicatorY,
            3,
            indicatorH
        };
        SDL_RenderFillRect(renderer, &indicator);
    }

    SDL_RenderSetClipRect(renderer, nullptr);
    m_needsDisplay = false;
}

// --- 惯性滚动 ---

void UIScrollView::update(float /*deltaTime*/) {
    if (m_isDragging) return;

    // 惯性衰减
    if (std::abs(m_velocityX) > MIN_VELOCITY || std::abs(m_velocityY) > MIN_VELOCITY) {
        m_offsetX = std::max(0, std::min(m_offsetX + (int)m_velocityX, m_maxOffsetX));
        m_offsetY = std::max(0, std::min(m_offsetY + (int)m_velocityY, m_maxOffsetY));

        m_velocityX *= m_decelerationRate;
        m_velocityY *= m_decelerationRate;

        if (std::abs(m_velocityX) < MIN_VELOCITY) m_velocityX = 0;
        if (std::abs(m_velocityY) < MIN_VELOCITY) m_velocityY = 0;

        setNeedsDisplay();
    }
}
