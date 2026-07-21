/**
 * @file UILabel.cpp
 * @brief UILabel 文本标签实现
 */

#include "UILabel.h"
#include "Theme.h"
#include <SDL2/SDL.h>

UILabel::UILabel()
    : UIView()
    , m_text("")
    , m_font(nullptr)
    , m_fontSize(FONT_BODY_SIZE)
    , m_textColor(COLOR_TEXT_PRIMARY)
    , m_alignment(ALIGN_LEFT)
    , m_maxLines(1)
    , m_texture(nullptr)
    , m_textRect({0, 0, 0, 0})
{
}

UILabel::~UILabel() {
    if (m_texture) {
        SDL_DestroyTexture(m_texture);
        m_texture = nullptr;
    }
}

void UILabel::setText(const std::string& text) {
    m_text = text;
    setNeedsDisplay();
}

std::string UILabel::getText() const {
    return m_text;
}

void UILabel::setFont(TTF_Font* font) {
    m_font = font;
    setNeedsDisplay();
}

void UILabel::setFontSize(int size) {
    m_fontSize = size;
    setNeedsDisplay();
}

int UILabel::getFontSize() const {
    return m_fontSize;
}

void UILabel::setTextColor(const SDL_Color& color) {
    m_textColor = color;
    setNeedsDisplay();
}

SDL_Color UILabel::getTextColor() const {
    return m_textColor;
}

void UILabel::setAlignment(Alignment align) {
    m_alignment = align;
    setNeedsDisplay();
}

UILabel::Alignment UILabel::getAlignment() const {
    return m_alignment;
}

void UILabel::setMaxLines(int lines) {
    m_maxLines = lines;
    setNeedsDisplay();
}

int UILabel::getMaxLines() const {
    return m_maxLines;
}

void UILabel::setNeedsDisplay() {
    // 释放旧纹理，下次 render 时重建
    if (m_texture) {
        SDL_DestroyTexture(m_texture);
        m_texture = nullptr;
    }
    UIView::setNeedsDisplay();
}

void UILabel::updateTexture(SDL_Renderer* renderer) {
    if (m_texture) return;  // 纹理仍然有效
    if (m_text.empty() || !m_font) return;

    // 设置字体大小
    TTF_SetFontSize(m_font, m_fontSize);

    SDL_Surface* surface = TTF_RenderUTF8_Blended(m_font, m_text.c_str(), m_textColor);
    if (!surface) {
        // 回退：尝试 Latin1
        surface = TTF_RenderText_Blended(m_font, m_text.c_str(), m_textColor);
    }
    if (!surface) return;

    m_texture = SDL_CreateTextureFromSurface(renderer, surface);
    m_textRect.w = surface->w;
    m_textRect.h = surface->h;
    SDL_FreeSurface(surface);

    // 按对齐方式调整位置
    switch (m_alignment) {
        case ALIGN_CENTER:
            m_textRect.x = (m_frame.w - m_textRect.w) / 2;
            break;
        case ALIGN_RIGHT:
            m_textRect.x = m_frame.w - m_textRect.w;
            break;
        case ALIGN_LEFT:
        default:
            m_textRect.x = 0;
            break;
    }
    // 垂直居中
    m_textRect.y = (m_frame.h - m_textRect.h) / 2;
}

void UILabel::render(SDL_Renderer* renderer) {
    if (m_hidden || m_alpha < 0.01f) return;

    // 先绘制父类背景
    UIView::render(renderer);

    // 更新/创建文本纹理
    updateTexture(renderer);

    // 绘制文本
    if (m_texture) {
        SDL_SetTextureAlphaMod(m_texture, (uint8_t)(m_alpha * 255));
        SDL_RenderCopy(renderer, m_texture, nullptr, &m_textRect);
    }
}
