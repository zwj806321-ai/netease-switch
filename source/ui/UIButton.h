/**
 * @file UIButton.h
 * @brief 按钮组件 — 支持触屏 + 手柄点击
 */

#pragma once

#include "UIView.h"
#include "UILabel.h"
#include <functional>
#include <string>

class UIButton : public UIView {
public:
    UIButton();
    virtual ~UIButton();

    // --- 文本 ---
    void setTitle(const std::string& title);
    std::string getTitle() const;

    // --- 颜色 ---
    void setNormalColor(const SDL_Color& color);
    void setHighlightedColor(const SDL_Color& color);
    void setSelectedColor(const SDL_Color& color);

    // --- 状态 ---
    void setSelected(bool selected);
    bool isSelected() const;
    void setEnabled(bool enabled);
    bool isEnabled() const;

    // --- 回调 ---
    void setOnClick(std::function<void()> callback);

    // --- 字体 ---
    void setFont(TTF_Font* font);
    void setFontSize(int size);
    void setTextColor(const SDL_Color& color);

    // --- 触摸 ---
    virtual bool onTouchDown(int x, int y) override;
    virtual bool onTouchUp(int x, int y) override;

    // --- 手柄 ---
    void handleControllerButton(bool pressed);

    // --- 渲染 ---
    virtual void render(SDL_Renderer* renderer) override;

    // 内嵌标签（只读）
    UILabel* getLabel() const;

private:
    UILabel* m_label;

    SDL_Color m_normalColor;
    SDL_Color m_highlightedColor;
    SDL_Color m_selectedColor;

    bool m_selected;
    bool m_enabled;
    bool m_isPressed;

    std::function<void()> m_onClick;
};
