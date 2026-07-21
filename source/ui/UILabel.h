/**
 * @file UILabel.h
 * @brief 文本标签组件 — 基于 SDL2_ttf 的中文文本渲染
 */

#pragma once

#include "UIView.h"
#include <SDL2/SDL_ttf.h>
#include <string>

class UILabel : public UIView {
public:
    UILabel();
    virtual ~UILabel();

    void setText(const std::string& text);
    std::string getText() const;

    void setFont(TTF_Font* font);
    void setFontSize(int size);
    int getFontSize() const;

    void setTextColor(const SDL_Color& color);
    SDL_Color getTextColor() const;

    // 对齐方式
    enum Alignment { ALIGN_LEFT, ALIGN_CENTER, ALIGN_RIGHT };
    void setAlignment(Alignment align);
    Alignment getAlignment() const;

    void setMaxLines(int lines);
    int getMaxLines() const;

    virtual void render(SDL_Renderer* renderer) override;
    virtual void setNeedsDisplay() override;

private:
    void updateTexture(SDL_Renderer* renderer);

    std::string m_text;
    TTF_Font* m_font;
    int m_fontSize;
    SDL_Color m_textColor;
    Alignment m_alignment;
    int m_maxLines;

    SDL_Texture* m_texture;
    SDL_Rect m_textRect;
};
