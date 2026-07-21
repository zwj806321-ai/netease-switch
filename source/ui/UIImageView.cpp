/**
 * @file UIImageView.cpp
 * @brief UIImageView 图片视图实现
 */

#include "UIImageView.h"
#include "Theme.h"
#include <algorithm>

UIImageView::UIImageView()
    : UIView()
    , m_texture(nullptr)
    , m_imageWidth(0)
    , m_imageHeight(0)
    , m_contentMode(MODE_ASPECT_FILL)
    , m_placeholderColor(COLOR_BG_LIGHT)
    , m_destRect({0, 0, 0, 0})
{
}

UIImageView::~UIImageView() {
    clearImage();
}

bool UIImageView::loadImage(const std::string& path, SDL_Renderer* renderer) {
    clearImage();

    SDL_Surface* surface = IMG_Load(path.c_str());
    if (!surface) {
        SDL_Log("UIImageView: Failed to load image: %s", path.c_str());
        return false;
    }

    bool ok = loadFromSurface(surface, renderer);
    SDL_FreeSurface(surface);
    return ok;
}

bool UIImageView::loadFromSurface(SDL_Surface* surface, SDL_Renderer* renderer) {
    clearImage();

    m_texture = SDL_CreateTextureFromSurface(renderer, surface);
    if (!m_texture) {
        SDL_Log("UIImageView: Failed to create texture");
        return false;
    }

    m_imageWidth = surface->w;
    m_imageHeight = surface->h;
    calculateDestRect();
    setNeedsDisplay();
    return true;
}

void UIImageView::clearImage() {
    if (m_texture) {
        SDL_DestroyTexture(m_texture);
        m_texture = nullptr;
    }
    m_imageWidth = 0;
    m_imageHeight = 0;
}

void UIImageView::setContentMode(ContentMode mode) {
    m_contentMode = mode;
    calculateDestRect();
    setNeedsDisplay();
}

UIImageView::ContentMode UIImageView::getContentMode() const {
    return m_contentMode;
}

void UIImageView::setPlaceholderColor(const SDL_Color& color) {
    m_placeholderColor = color;
    setNeedsDisplay();
}

bool UIImageView::hasImage() const {
    return m_texture != nullptr;
}

void UIImageView::calculateDestRect() {
    if (m_imageWidth == 0 || m_imageHeight == 0) return;

    int vw = m_frame.w;
    int vh = m_frame.h;
    float imgAspect = (float)m_imageWidth / m_imageHeight;
    float viewAspect = (float)vw / vh;

    switch (m_contentMode) {
        case MODE_SCALE_TO_FILL:
            m_destRect = {0, 0, vw, vh};
            break;

        case MODE_ASPECT_FIT: {
            if (imgAspect > viewAspect) {
                int h = (int)(vw / imgAspect);
                m_destRect = {0, (vh - h) / 2, vw, h};
            } else {
                int w = (int)(vh * imgAspect);
                m_destRect = {(vw - w) / 2, 0, w, vh};
            }
            break;
        }

        case MODE_ASPECT_FILL: {
            if (imgAspect > viewAspect) {
                int w = (int)(vh * imgAspect);
                m_destRect = {(vw - w) / 2, 0, w, vh};
            } else {
                int h = (int)(vw / imgAspect);
                m_destRect = {0, (vh - h) / 2, vw, h};
            }
            break;
        }
    }
}

void UIImageView::render(SDL_Renderer* renderer) {
    if (m_hidden || m_alpha < 0.01f) return;

    // 无图片时显示占位色
    if (!m_texture) {
        SDL_SetRenderDrawColor(renderer,
            m_placeholderColor.r, m_placeholderColor.g,
            m_placeholderColor.b, m_placeholderColor.a);
        SDL_Rect rect = {0, 0, m_frame.w, m_frame.h};
        SDL_RenderFillRect(renderer, &rect);
        return;
    }

    // 绘制图片
    SDL_SetTextureAlphaMod(m_texture, (uint8_t)(m_alpha * 255));
    SDL_RenderCopy(renderer, m_texture, nullptr, &m_destRect);
    m_needsDisplay = false;
}
