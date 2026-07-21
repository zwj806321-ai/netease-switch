# 06 — 编码规范

## 文件组织

- 每个类独立一对 `.h` / `.cpp` 文件
- 文件名与类名一致：`UIView.h` / `UIView.cpp`
- 头文件使用 `#pragma once` 防重复
- 所有代码在 `source/` 目录下

## 命名规范

| 元素 | 规范 | 示例 |
|------|------|------|
| 类名 | PascalCase | `UIView`, `AudioPlayer`, `HttpClient` |
| 方法名 | camelCase | `setBackgroundColor()`, `loadImage()` |
| 成员变量 | camelCase + 前缀 `m_` | `m_frame`, `m_isPlaying` |
| 常量 | UPPER_SNAKE_CASE | `COLOR_PRIMARY`, `FONT_TITLE` |
| 文件名 | 与类名一致 | `UIView.h`, `UIView.cpp` |
| 枚举 | PascalCase | `PageType::Discover` |

## 注释规范

```cpp
/**
 * @brief 设置视图背景颜色
 * @param r 红色分量 0-255
 * @param g 绿色分量 0-255
 * @param b 蓝色分量 0-255
 * @param a 透明度 0-255
 */
void setBackgroundColor(uint8_t r, uint8_t g, uint8_t b, uint8_t a = 255);
```

- 每个公开方法必须有 `@brief` 注释
- 复杂逻辑用行注释说明
- TODO/FIXME 用 `// TODO:` `// FIXME:` 格式

## 头文件结构

```cpp
#pragma once

#include <string>
#include "UIView.h"

class UILabel : public UIView {
public:
    UILabel();
    virtual ~UILabel();
    
    void setText(const std::string& text);
    void setFontSize(int size);
    
    virtual void render(SDL_Renderer* renderer) override;
    
private:
    std::string m_text;
    int m_fontSize;
};
```

## 错误处理

- 网络请求失败返回空数据，不抛异常
- UI 渲染失败用默认占位图
- 所有 SDL 指针使用后检查 `nullptr`
- 用 `SDL_Log()` 记录关键节点日志

## 内存管理

- 使用 `new`/`delete`，在析构函数中释放资源
- SDL 纹理在不再使用时调用 `SDL_DestroyTexture()`
- SDL 字体在不再使用时调用 `TTF_CloseFont()`
- 避免在渲染循环中分配内存

## 编译要求

- 编译器：GCC 14+ (devkitA64)
- 标准：C++17
- 编译选项：`-Wall -Wextra -O2 -g`
- 严格零警告（Warnings as Errors 在后期开启）
