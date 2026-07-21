/**
 * @file UIView.cpp
 * @brief UIView 基类实现
 */

#include "UIView.h"
#include <algorithm>

UIView::UIView()
    : m_frame({0, 0, 0, 0})
    , m_backgroundColor({255, 255, 255, 0})  // 默认透明
    , m_cornerRadius(0)
    , m_hidden(false)
    , m_alpha(1.0f)
    , m_tag(0)
    , m_parent(nullptr)
    , m_needsDisplay(true)
{
}

UIView::~UIView() {
    for (UIView* child : m_subviews) {
        delete child;
    }
    m_subviews.clear();
}

// --- 几何 ---

void UIView::setFrame(int x, int y, int w, int h) {
    m_frame = {x, y, w, h};
    setNeedsDisplay();
}

void UIView::setFrame(const SDL_Rect& rect) {
    m_frame = rect;
    setNeedsDisplay();
}

SDL_Rect UIView::getFrame() const {
    return m_frame;
}

int UIView::getX() const      { return m_frame.x; }
int UIView::getY() const      { return m_frame.y; }
int UIView::getWidth() const  { return m_frame.w; }
int UIView::getHeight() const { return m_frame.h; }

// --- 样式 ---

void UIView::setBackgroundColor(const SDL_Color& color) {
    m_backgroundColor = color;
    setNeedsDisplay();
}

void UIView::setBackgroundColor(uint8_t r, uint8_t g, uint8_t b, uint8_t a) {
    m_backgroundColor = {r, g, b, a};
    setNeedsDisplay();
}

SDL_Color UIView::getBackgroundColor() const {
    return m_backgroundColor;
}

void UIView::setCornerRadius(int radius) {
    m_cornerRadius = radius;
    setNeedsDisplay();
}

int UIView::getCornerRadius() const {
    return m_cornerRadius;
}

void UIView::setHidden(bool hidden) {
    m_hidden = hidden;
    setNeedsDisplay();
}

bool UIView::isHidden() const {
    return m_hidden;
}

void UIView::setAlpha(float alpha) {
    m_alpha = std::max(0.0f, std::min(1.0f, alpha));
    setNeedsDisplay();
}

float UIView::getAlpha() const {
    return m_alpha;
}

// --- 子视图 ---

void UIView::addSubview(UIView* child) {
    if (child && child->m_parent != this) {
        if (child->m_parent) {
            child->removeFromParent();
        }
        child->m_parent = this;
        m_subviews.push_back(child);
        setNeedsDisplay();
    }
}

void UIView::removeFromParent() {
    if (m_parent) {
        auto& siblings = m_parent->m_subviews;
        siblings.erase(
            std::remove(siblings.begin(), siblings.end(), this),
            siblings.end()
        );
        m_parent->setNeedsDisplay();
        m_parent = nullptr;
    }
}

UIView* UIView::getParent() const {
    return m_parent;
}

std::vector<UIView*>& UIView::getSubviews() {
    return m_subviews;
}

// --- 触摸 ---

UIView* UIView::hitTest(int x, int y) {
    if (m_hidden || m_alpha < 0.01f) return nullptr;

    // 先检查子视图（后添加的在上面）
    for (auto it = m_subviews.rbegin(); it != m_subviews.rend(); ++it) {
        UIView* child = *it;
        UIView* hit = child->hitTest(x - m_frame.x, y - m_frame.y);
        if (hit) return hit;
    }

    // 再检查自己
    if (x >= 0 && x < m_frame.w && y >= 0 && y < m_frame.h) {
        return this;
    }
    return nullptr;
}

bool UIView::onTouchDown(int /*x*/, int /*y*/) { return false; }
bool UIView::onTouchUp(int /*x*/, int /*y*/)   { return false; }
bool UIView::onTouchMove(int /*x*/, int /*y*/) { return false; }

// --- 渲染 ---

void UIView::render(SDL_Renderer* renderer) {
    if (m_hidden || m_alpha < 0.01f) return;

    // 绘制背景
    if (m_backgroundColor.a > 0) {
        SDL_SetRenderDrawColor(renderer,
            m_backgroundColor.r, m_backgroundColor.g,
            m_backgroundColor.b, m_backgroundColor.a);

        if (m_alpha < 1.0f) {
            SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
            SDL_SetRenderDrawColor(renderer,
                m_backgroundColor.r, m_backgroundColor.g,
                m_backgroundColor.b,
                (uint8_t)(m_backgroundColor.a * m_alpha));
        }

        if (m_cornerRadius > 0) {
            drawRoundedRect(renderer, 0, 0, m_frame.w, m_frame.h,
                           m_cornerRadius, m_backgroundColor);
        } else {
            SDL_Rect rect = {0, 0, m_frame.w, m_frame.h};
            SDL_RenderFillRect(renderer, &rect);
        }
    }

    // 绘制子视图
    for (UIView* child : m_subviews) {
        if (!child->m_hidden) {
            // 保存并移动渲染坐标
            SDL_Rect viewport;
            SDL_RenderGetViewport(renderer, &viewport);

            SDL_Rect childViewport = {
                viewport.x + m_frame.x + child->m_frame.x,
                viewport.y + m_frame.y + child->m_frame.y,
                child->m_frame.w,
                child->m_frame.h
            };
            SDL_RenderSetViewport(renderer, &childViewport);
            child->render(renderer);
            SDL_RenderSetViewport(renderer, &viewport);
        }
    }

    m_needsDisplay = false;
}

void UIView::setNeedsDisplay() {
    m_needsDisplay = true;
}

bool UIView::needsDisplay() const {
    if (m_needsDisplay) return true;
    for (const UIView* child : m_subviews) {
        if (child->needsDisplay()) return true;
    }
    return false;
}

// --- 圆角矩形绘制 ---
// 使用 Bresenham 简化版：绘制实心矩形 + 用背景色画四角

void UIView::drawRoundedRect(SDL_Renderer* renderer,
                              int x, int y, int w, int h,
                              int radius, const SDL_Color& color) {
    // 先画主体矩形
    SDL_Rect inner = {x + radius, y, w - radius * 2, h};
    SDL_RenderFillRect(renderer, &inner);

    inner = {x, y + radius, w, h - radius * 2};
    SDL_RenderFillRect(renderer, &inner);

    // 画四个圆角（用扇形近似 — 逐像素太慢，用填充圆代替）
    auto fillCirclePart = [&](int cx, int cy, int r) {
        for (int dy = -r; dy <= r; dy++) {
            for (int dx = -r; dx <= r; dx++) {
                if (dx * dx + dy * dy <= r * r) {
                    SDL_RenderDrawPoint(renderer, cx + dx, cy + dy);
                }
            }
        }
    };

    fillCirclePart(x + radius,          y + radius,           radius);
    fillCirclePart(x + w - radius - 1,  y + radius,           radius);
    fillCirclePart(x + radius,          y + h - radius - 1,   radius);
    fillCirclePart(x + w - radius - 1,  y + h - radius - 1,   radius);
}

// --- 标签 ---

void UIView::setTag(int tag) {
    m_tag = tag;
}

int UIView::getTag() const {
    return m_tag;
}
