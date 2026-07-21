/**
 * @file UIView.h
 * @brief UI 组件基类 — 所有 UI 元素的父类
 *
 * 提供 frame、背景色、圆角、子视图管理、触摸事件等基础能力。
 */

#pragma once

#include <SDL2/SDL.h>
#include <vector>
#include <functional>

class UIView {
public:
    UIView();
    virtual ~UIView();

    // --- 几何 ---
    void setFrame(int x, int y, int w, int h);
    void setFrame(const SDL_Rect& rect);
    SDL_Rect getFrame() const;
    int getX() const;
    int getY() const;
    int getWidth() const;
    int getHeight() const;

    // --- 样式 ---
    void setBackgroundColor(const SDL_Color& color);
    void setBackgroundColor(uint8_t r, uint8_t g, uint8_t b, uint8_t a = 255);
    SDL_Color getBackgroundColor() const;
    void setCornerRadius(int radius);
    int getCornerRadius() const;
    void setHidden(bool hidden);
    bool isHidden() const;
    void setAlpha(float alpha);
    float getAlpha() const;

    // --- 子视图 ---
    void addSubview(UIView* child);
    void removeFromParent();
    UIView* getParent() const;
    std::vector<UIView*>& getSubviews();

    // --- 触摸 ---
    virtual UIView* hitTest(int x, int y);
    virtual bool onTouchDown(int x, int y);
    virtual bool onTouchUp(int x, int y);
    virtual bool onTouchMove(int x, int y);

    // --- 渲染 ---
    virtual void render(SDL_Renderer* renderer);
    virtual void setNeedsDisplay();
    bool needsDisplay() const;

    // --- 圆角绘制辅助 ---
    static void drawRoundedRect(SDL_Renderer* renderer,
                                int x, int y, int w, int h,
                                int radius, const SDL_Color& color);

    // --- 标签 ---
    void setTag(int tag);
    int getTag() const;

protected:
    SDL_Rect m_frame;
    SDL_Color m_backgroundColor;
    int m_cornerRadius;
    bool m_hidden;
    float m_alpha;
    int m_tag;

    UIView* m_parent;
    std::vector<UIView*> m_subviews;

    bool m_needsDisplay;
};
