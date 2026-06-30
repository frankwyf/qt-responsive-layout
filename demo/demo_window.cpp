// SPDX-License-Identifier: MIT
#include "demo_window.h"
#include "responsive_layout.h"
#include "responsive_label.h"
#include <QScrollArea>
#include <climits>

namespace {
// Widget role names
const QString kHeader      = QStringLiteral("header");
const QString kNavBar      = QStringLiteral("navbar");
const QString kSidebar     = QStringLiteral("sidebar");
const QString kSearchBox   = QStringLiteral("search");
const QString kSearchBtn   = QStringLiteral("search_btn");
const QString kContent     = QStringLiteral("content");
const QString kFooter      = QStringLiteral("footer");
const QString kScrollArea  = QStringLiteral("scroll_area");

// Colors
const QString cHeader    = QStringLiteral("#6C63FF");
const QString cNavBar    = QStringLiteral("#FF6584");
const QString cSidebar   = QStringLiteral("#43B97F");
const QString cSearchBox = QStringLiteral("#7EC8E3");
const QString cSearchBtn = QStringLiteral("#00B4D8");
const QString cContent   = QStringLiteral("#FFC93C");
const QString cFooter    = QStringLiteral("#9B59B6");
} // namespace

DemoWindow::DemoWindow(QWidget* parent)
    : QWidget(parent) {
    setWindowTitle("Qt Responsive Layout Demo");
    setMinimumSize(320, 320);
    setMaximumSize(1920, 1080);
    buildLayout();
}

void DemoWindow::buildLayout() {
    auto* layout = new ResponsiveLayout(this);

    // --- Define responsive rules ---
    // Header: always full width, 50px tall
    layout->addLayoutRule({kHeader, {{0, INT_MAX, 0, INT_MAX,
        [](const QRect& r) { return QRect(r.x(), r.y(), r.width(), 50); }
    }}});

    // Navbar: below header, adapts width
    layout->addLayoutRule({kNavBar, {
        {0, INT_MAX, 0, INT_MAX,
            [](const QRect& r) { return QRect(r.x(), r.y() + 50, r.width(), 40); }},
        {800, INT_MAX, 0, INT_MAX,
            [](const QRect& r) { return QRect(r.x(), r.y() + 50, r.width() * 3 / 4, 40); }}
    }});

    // Sidebar: hidden on small, shown on large
    layout->addLayoutRule({kSidebar, {
        {0, 599, 0, INT_MAX,
            [](const QRect&) { return QRect(-1, -1, 0, 0); }},
        {600, INT_MAX, 0, INT_MAX,
            [](const QRect& r) { return QRect(r.x(), r.y() + 90, r.width() / 5, r.height() - 130); }}
    }});

    // Search box
    layout->addLayoutRule({kSearchBox, {
        {0, 599, 0, INT_MAX,
            [](const QRect& r) { return QRect(r.x() + 10, r.y() + 95, r.width() - 80, 35); }},
        {600, INT_MAX, 0, INT_MAX,
            [](const QRect& r) { return QRect(r.x() + r.width() / 5 + 10, r.y() + 95, r.width() / 2, 35); }}
    }});

    // Search button
    layout->addLayoutRule({kSearchBtn, {
        {0, 599, 0, INT_MAX,
            [](const QRect& r) { return QRect(r.x() + r.width() - 65, r.y() + 95, 55, 35); }},
        {600, INT_MAX, 0, INT_MAX,
            [](const QRect& r) {
                int x = r.x() + r.width() / 5 + r.width() / 2 + 15;
                return QRect(x, r.y() + 95, 80, 35);
            }}
    }});

    // Scroll area for content grid
    layout->addLayoutRule({kScrollArea, {
        {0, 599, 0, INT_MAX,
            [](const QRect& r) { return QRect(r.x() + 5, r.y() + 140, r.width() - 10, r.height() - 180); }},
        {600, INT_MAX, 0, INT_MAX,
            [](const QRect& r) {
                int left = r.x() + r.width() / 5 + 5;
                return QRect(left, r.y() + 140, r.width() - r.width() / 5 - 10, r.height() - 180);
            }}
    }});

    // Footer: always at bottom
    layout->addLayoutRule({kFooter, {{0, INT_MAX, 0, INT_MAX,
        [](const QRect& r) { return QRect(r.x(), r.y() + r.height() - 35, r.width(), 35); }
    }}});

    // --- Add widgets ---
    layout->addWidget(new ResponsiveLabel(kHeader, cHeader));
    layout->addWidget(new ResponsiveLabel(kNavBar, cNavBar));
    layout->addWidget(new ResponsiveLabel(kSidebar, cSidebar));
    layout->addWidget(new ResponsiveLabel(kSearchBox, cSearchBox));
    layout->addWidget(new ResponsiveLabel(kSearchBtn, cSearchBtn));

    // Build scrollable content grid
    auto* scrollContent = new QWidget();
    auto* gridLayout = new ResponsiveLayout(scrollContent);

    // Content items in the grid
    for (int i = 0; i < 12; ++i) {
        QString itemName = QStringLiteral("item_%1").arg(i);
        QString color = (i % 2 == 0) ? QStringLiteral("#E8D5B7") : QStringLiteral("#B7D5E8");
        gridLayout->addWidget(new ResponsiveLabel(itemName, color));

        int row = i / 3;
        int col = i % 3;
        gridLayout->addLayoutRule({itemName, {{0, INT_MAX, 0, INT_MAX,
            [row, col](const QRect& r) {
                int cols = 3;
                int cellW = r.width() / cols - 10;
                int cellH = 100;
                int x = r.x() + col * (cellW + 10) + 5;
                int y = r.y() + row * (cellH + 10) + 5;
                return QRect(x, y, cellW, cellH);
            }
        }}});
    }

    scrollContent->setMinimumHeight(500);
    scrollContent->setLayout(gridLayout);

    auto* scrollArea = new QScrollArea();
    scrollArea->setWidget(scrollContent);
    scrollArea->setWidgetResizable(true);
    scrollArea->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    scrollArea->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    layout->addWidget(scrollArea);

    layout->addWidget(new ResponsiveLabel(kFooter, cFooter));

    setLayout(layout);
}
