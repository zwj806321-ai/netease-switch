/**
 * @file SearchPage.h
 * @brief 搜索页 — 搜索框 + 结果列表
 */

#pragma once

#include "../ui/UIView.h"
#include "../ui/UIScrollView.h"
#include "../ui/UILabel.h"
#include "../ui/UIButton.h"
#include "../models/Models.h"

class SearchPage : public UIView {
public:
    SearchPage();
    virtual ~SearchPage();

private:
    void buildUI();
    void performSearch(const std::string& keywords);
    void displayResults(const SearchResult& result);

    UIView* m_searchBar;
    UILabel* m_searchPlaceholder;
    UILabel* m_hintLabel;
    UIScrollView* m_resultList;

    std::string m_searchText;
    bool m_searchActive;
};
