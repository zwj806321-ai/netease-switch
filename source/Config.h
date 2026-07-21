/**
 * @file Config.h
 * @brief 全局配置文件
 *
 * 修改 API_BASE_URL 指向你的 NeteaseCloudMusicApi 服务器地址。
 */

#pragma once

#include <SDL2/SDL.h>

// ============================================================
// API 服务器配置
// ============================================================

// NeteaseCloudMusicApi 地址 (你的局域网 PC IP)
#define API_BASE_URL "http://192.168.1.100:3000"

// 请求超时时间 (秒)
#define HTTP_TIMEOUT 10

// ============================================================
// 字体配置
// ============================================================

// 中文字体路径 (RomFS 内的路径)
#define FONT_PATH "romfs:/fonts/SourceHanSansSC-Regular.otf"

// ============================================================
// 调试开关
// ============================================================

// 开启调试日志 (发布时注释掉)
#define DEBUG_MODE 1

#ifdef DEBUG_MODE
  #define DEBUG_LOG(fmt, ...) SDL_Log("[DEBUG] " fmt, ##__VA_ARGS__)
#else
  #define DEBUG_LOG(fmt, ...)
#endif
