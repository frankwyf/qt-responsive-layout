// SPDX-License-Identifier: MIT
#include "responsive_layout.h"
#include "responsive_label.h"
#include <QWidget>
#include <QScrollArea>

ResponsiveLayout::ResponsiveLayout(QWidget* parent)
    : QLayout(parent) {}

ResponsiveLayout::~ResponsiveLayout() {
    QLayoutItem* item;
    while ((item = takeAt(0)))
        delete item;
}

void ResponsiveLayout::addLayoutRule(const WidgetLayout& wl) {
    m_rules.push_back(wl);
}

void ResponsiveLayout::clearLayoutRules() {
    m_rules.clear();
}

QRect ResponsiveLayout::resolveWidget(const QString& name, const QRect& container) const {
    for (const auto& wl : m_rules) {
        if (wl.name == name) {
            return wl.resolve(container);
        }
    }
    return QRect(-1, -1, 0, 0);
}

void ResponsiveLayout::setGeometry(const QRect& r) {
    QLayout::setGeometry(r);

    for (int i = 0; i < m_items.size(); ++i) {
        QLayoutItem* item = m_items.at(i);
        QWidget* widget = item->widget();
        if (!widget) continue;

        QString name;

        // Try ResponsiveLabel
        auto* label = qobject_cast<ResponsiveLabel*>(widget);
        if (label) {
            name = label->roleName();
        }

        // Try QScrollArea
        auto* area = qobject_cast<QScrollArea*>(widget);
        if (area) {
            name = QStringLiteral("scroll_area");
        }

        if (name.isEmpty()) continue;

        QRect geo = resolveWidget(name, r);
        if (geo.width() > 0 && geo.height() > 0) {
            widget->setGeometry(geo);
            widget->show();
        } else {
            widget->setGeometry(-1, -1, 0, 0);
        }
    }
}

int ResponsiveLayout::count() const {
    return m_items.size();
}

QLayoutItem* ResponsiveLayout::itemAt(int index) const {
    return m_items.value(index);
}

QLayoutItem* ResponsiveLayout::takeAt(int index) {
    if (index >= 0 && index < m_items.size())
        return m_items.takeAt(index);
    return nullptr;
}

void ResponsiveLayout::addItem(QLayoutItem* item) {
    m_items.append(item);
}

QSize ResponsiveLayout::sizeHint() const {
    return minimumSize();
}

QSize ResponsiveLayout::minimumSize() const {
    return QSize(320, 320);
}
