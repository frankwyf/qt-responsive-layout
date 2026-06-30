// SPDX-License-Identifier: MIT
#ifndef QT_RESPONSIVE_LAYOUT_H
#define QT_RESPONSIVE_LAYOUT_H

#include <QLayout>
#include <QList>
#include <vector>
#include "layout_breakpoint.h"

/**
 * @brief A custom QLayout that positions child widgets responsively.
 *
 * Widgets are positioned based on declarative WidgetLayout rules that
 * adapt to the available container size -- similar to CSS media queries
 * but implemented in C++ for Qt Widgets.
 */
class ResponsiveLayout : public QLayout {
    Q_OBJECT
public:
    explicit ResponsiveLayout(QWidget* parent = nullptr);
    ~ResponsiveLayout() override;

    void addLayoutRule(const WidgetLayout& wl);
    void clearLayoutRules();
    const std::vector<WidgetLayout>& layoutRules() const { return m_rules; }

    // QLayout interface
    void setGeometry(const QRect& rect) override;
    void addItem(QLayoutItem* item) override;
    QSize sizeHint() const override;
    QSize minimumSize() const override;
    int count() const override;
    QLayoutItem* itemAt(int index) const override;
    QLayoutItem* takeAt(int index) override;

private:
    QList<QLayoutItem*> m_items;
    std::vector<WidgetLayout> m_rules;

    QRect resolveWidget(const QString& name, const QRect& container) const;
};

#endif // QT_RESPONSIVE_LAYOUT_H
