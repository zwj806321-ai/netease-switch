/**
 * @file UIButton.cpp
 * @brief UIButton 按钮实现
 */

#include "UIButton.h"
#include "Theme.h"

UIButton::UIButton()
    : UIView()
    , m_label(new UILabel())
    , m_normalColor(COLOR_PRIMARY)
    , m_highlightedColor(COLOR_PRIMARY_DARK)
    , m_selectedColor(COLOR_PRIMARY_LIGHT)
    , m_selected(false)
    , m_enabled(true)
    , m_isPressed(false)
    , m_onClick(nullptr)
{
    m_cornerRadius = RADIUS_BUTTON;
    m_backgroundColor = m_normalColor;
    setFrame(0, 0, BUTTON_MIN_TOUCH, BUTTON_MIN_TOUCH);

    m_label->setTextColor(COLOR_NAV_TEXT);
    m_label->setAlignment(UILabel::ALIGN_CENTER);
    addSubview(m_label);
}

UIButton::~UIButton() {
    // m_label 由 UIView 析构自动释放
}

void UIButton::setTitle(const std::string& title) {
    m_label->setText(title);
}

std::string UIButton::getTitle() const {
    return m_label->getText();
}

void UIButton::setNormalColor(const SDL_Color& color) {
    m_normalColor = color;
    if (!m_selected && !m_isPressed) {
        m_backgroundColor = color;
    }
    setNeedsDisplay();
}

void UIButton::setHighlightedColor(const SDL_Color& color) {
    m_highlightedColor = color;
    if (m_isPressed) {
        m_backgroundColor = color;
    }
    setNeedsDisplay();
}

void UIButton::setSelectedColor(const SDL_Color& color) {
    m_selectedColor = color;
    if (m_selected) {
        m_backgroundColor = color;
    }
    setNeedsDisplay();
}

void UIButton::setSelected(bool selected) {
    m_selected = selected;
    m_backgroundColor = selected ? m_selectedColor : m_normalColor;
    setNeedsDisplay();
}

bool UIButton::isSelected() const {
    return m_selected;
}

void UIButton::setEnabled(bool enabled) {
    m_enabled = enabled;
    m_alpha = enabled ? 1.0f : 0.5f;
    setNeedsDisplay();
}

bool UIButton::isEnabled() const {
    return m_enabled;
}

void UIButton::setOnClick(std::function<void()> callback) {
    m_onClick = callback;
}

void UIButton::setFont(TTF_Font* font) {
    m_label->setFont(font);
}

void UIButton::setFontSize(int size) {
    m_label->setFontSize(size);
}

void UIButton::setTextColor(const SDL_Color& color) {
    m_label->setTextColor(color);
}

bool UIButton::onTouchDown(int /*x*/, int /*y*/) {
    if (!m_enabled) return false;
    m_isPressed = true;
    m_backgroundColor = m_highlightedColor;
    setNeedsDisplay();
    return true;
}

bool UIButton::onTouchUp(int /*x*/, int /*y*/) {
    if (!m_enabled) return false;
    m_isPressed = false;
    m_backgroundColor = m_selected ? m_selectedColor : m_normalColor;
    setNeedsDisplay();

    if (m_onClick) {
        m_onClick();
    }
    return true;
}

void UIButton::handleControllerButton(bool pressed) {
    if (!m_enabled) return;

    if (pressed) {
        m_isPressed = true;
        m_backgroundColor = m_highlightedColor;
    } else {
        m_isPressed = false;
        m_backgroundColor = m_selected ? m_selectedColor : m_normalColor;
        if (m_onClick) {
            m_onClick();
        }
    }
    setNeedsDisplay();
}

void UIButton::render(SDL_Renderer* renderer) {
    // 更新 label 尺寸
    m_label->setFrame(0, 0, m_frame.w, m_frame.h);
    UIView::render(renderer);
}

UILabel* UIButton::getLabel() const {
    return m_label;
}
