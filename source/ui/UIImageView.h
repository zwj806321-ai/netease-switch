/**
 * @file UIImageView.h
 * @brief 图片视图 — 支持本地文件和网络加载
 */

#pragma once

#include "UIView.h"
#include <SDL2/SDL_image.h>
#include <string>

class UIImageView : public UIView {
public:
    UIImageView();
    virtual ~UIImageView();

    // --- 图片加载 ---
    bool loadImage(const std::string& path, SDL_Renderer* renderer);
    bool loadFromSurface(SDL_Surface* surface, SDL_Renderer* renderer);
    void clearImage();

    // --- 显示模式 ---
    enum ContentMode {
        MODE_SCALE_TO_FILL,     // 拉伸填满
        MODE_ASPECT_FIT,       // 等比缩放（留黑边）
        MODE_ASPECT_FILL       // 等比缩放（裁剪）
    };
    void setContentMode(ContentMode mode);
    ContentMode getContentMode() const;

    // --- 占位图 ---
    void setPlaceholderColor(const SDL_Color& color);

    // --- 渲染 ---
    virtual void render(SDL_Renderer* renderer) override;

    bool hasImage() const;

private:
    SDL_Texture* m_texture;
    int m_imageWidth;
    int m_imageHeight;
    ContentMode m_contentMode;
    SDL_Color m_placeholderColor;

    void calculateDestRect();
    SDL_Rect m_destRect;
};
