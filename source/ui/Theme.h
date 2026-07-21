/**
 * @file Theme.h
 * @brief 全局主题定义 — 网易云红白配色、字体、间距常量
 *
 * 所有 UI 组件引用此文件，保证视觉一致性。
 * 规范详见 docs/03-design-specification.md
 */

#pragma once

#include <SDL2/SDL.h>

// ============================================================
// 配色方案 (网易云红白)
// ============================================================

#define COLOR_PRIMARY_R       198
#define COLOR_PRIMARY_G       47
#define COLOR_PRIMARY_B       47
#define COLOR_PRIMARY_A       255

#define COLOR_PRIMARY_LIGHT_R 236
#define COLOR_PRIMARY_LIGHT_G 65
#define COLOR_PRIMARY_LIGHT_B 65
#define COLOR_PRIMARY_LIGHT_A 255

#define COLOR_PRIMARY_DARK_R  158
#define COLOR_PRIMARY_DARK_G  32
#define COLOR_PRIMARY_DARK_B  32
#define COLOR_PRIMARY_DARK_A  255

#define COLOR_BG_WHITE_R      255
#define COLOR_BG_WHITE_G      255
#define COLOR_BG_WHITE_B      255
#define COLOR_BG_WHITE_A      255

#define COLOR_BG_LIGHT_R      245
#define COLOR_BG_LIGHT_G      245
#define COLOR_BG_LIGHT_B      245
#define COLOR_BG_LIGHT_A      255

#define COLOR_TEXT_PRIMARY_R   51
#define COLOR_TEXT_PRIMARY_G   51
#define COLOR_TEXT_PRIMARY_B   51
#define COLOR_TEXT_PRIMARY_A   255

#define COLOR_TEXT_SECONDARY_R 153
#define COLOR_TEXT_SECONDARY_G 153
#define COLOR_TEXT_SECONDARY_B 153
#define COLOR_TEXT_SECONDARY_A 255

#define COLOR_DIVIDER_R        229
#define COLOR_DIVIDER_G        229
#define COLOR_DIVIDER_B        229
#define COLOR_DIVIDER_A        255

// 预定义 SDL_Color
const SDL_Color COLOR_PRIMARY        = {COLOR_PRIMARY_R, COLOR_PRIMARY_G, COLOR_PRIMARY_B, COLOR_PRIMARY_A};
const SDL_Color COLOR_PRIMARY_LIGHT  = {COLOR_PRIMARY_LIGHT_R, COLOR_PRIMARY_LIGHT_G, COLOR_PRIMARY_LIGHT_B, COLOR_PRIMARY_LIGHT_A};
const SDL_Color COLOR_PRIMARY_DARK   = {COLOR_PRIMARY_DARK_R, COLOR_PRIMARY_DARK_G, COLOR_PRIMARY_DARK_B, COLOR_PRIMARY_DARK_A};
const SDL_Color COLOR_BG_WHITE       = {COLOR_BG_WHITE_R, COLOR_BG_WHITE_G, COLOR_BG_WHITE_B, COLOR_BG_WHITE_A};
const SDL_Color COLOR_BG_LIGHT       = {COLOR_BG_LIGHT_R, COLOR_BG_LIGHT_G, COLOR_BG_LIGHT_B, COLOR_BG_LIGHT_A};
const SDL_Color COLOR_TEXT_PRIMARY   = {COLOR_TEXT_PRIMARY_R, COLOR_TEXT_PRIMARY_G, COLOR_TEXT_PRIMARY_B, COLOR_TEXT_PRIMARY_A};
const SDL_Color COLOR_TEXT_SECONDARY = {COLOR_TEXT_SECONDARY_R, COLOR_TEXT_SECONDARY_G, COLOR_TEXT_SECONDARY_B, COLOR_TEXT_SECONDARY_A};
const SDL_Color COLOR_DIVIDER        = {COLOR_DIVIDER_R, COLOR_DIVIDER_G, COLOR_DIVIDER_B, COLOR_DIVIDER_A};

// 导航栏专用
const SDL_Color COLOR_NAV_BG      = COLOR_PRIMARY;         // 红色背景
const SDL_Color COLOR_NAV_TEXT    = COLOR_BG_WHITE;        // 白色文字
const SDL_Color COLOR_NAV_ACTIVE  = COLOR_PRIMARY_LIGHT;   // 选中态

// ============================================================
// 字体规范
// ============================================================

#define FONT_TITLE_SIZE     28
#define FONT_SUBTITLE_SIZE  20
#define FONT_BODY_SIZE      18
#define FONT_CAPTION_SIZE   14
#define FONT_NAV_SIZE       16

// ============================================================
// 间距系统 (8px 基准)
// ============================================================

#define SPACING_XS   4
#define SPACING_SM   8
#define SPACING_MD   16
#define SPACING_LG   24
#define SPACING_XL   32

// ============================================================
// 圆角规范
// ============================================================

#define RADIUS_CARD     8
#define RADIUS_BUTTON   6
#define RADIUS_PROGRESS 3

// ============================================================
// 组件尺寸
// ============================================================

#define NAV_WIDTH             200
#define PLAYER_BAR_HEIGHT     64
#define SONG_ROW_HEIGHT       56
#define CARD_WIDTH            180
#define CARD_HEIGHT           220
#define CARD_COVER_SIZE       180
#define BUTTON_MIN_TOUCH      44
