// SPDX-License-Identifier: MIT
#ifndef QT_RESPONSIVE_LAYOUT_BREAKPOINT_H
#define QT_RESPONSIVE_LAYOUT_BREAKPOINT_H

#include <functional>
#include <vector>
#include <climits>
#include <QRect>
#include <QString>

/**
 * @brief A single positioning rule with width/height constraints.
 */
struct LayoutRule {
    int minWidth = 0;
    int maxWidth = INT_MAX;
    int minHeight = 0;
    int maxHeight = INT_MAX;
    std::function<QRect(const QRect& container)> geometry;

    bool matches(const QRect& container) const {
        return container.width() >= minWidth && container.width() <= maxWidth &&
               container.height() >= minHeight && container.height() <= maxHeight;
    }
};

/**
 * @brief Associates a named widget with a list of responsive rules.
 */
struct WidgetLayout {
    QString name;
    std::vector<LayoutRule> rules;

    QRect resolve(const QRect& container) const {
        for (auto it = rules.rbegin(); it != rules.rend(); ++it) {
            if (it->matches(container)) {
                return it->geometry(container);
            }
        }
        return QRect(-1, -1, 0, 0);
    }
};

/**
 * @brief Predefined responsive breakpoints (width thresholds).
 */
enum class Breakpoint {
    XSmall = 0,
    Small  = 400,
    Medium = 600,
    Large  = 800,
    XLarge = 1024
};

inline Breakpoint getBreakpoint(int width) {
    if (width < 400)  return Breakpoint::XSmall;
    if (width < 600)  return Breakpoint::Small;
    if (width < 800)  return Breakpoint::Medium;
    if (width < 1024) return Breakpoint::Large;
    return Breakpoint::XLarge;
}

#endif // QT_RESPONSIVE_LAYOUT_BREAKPOINT_H
