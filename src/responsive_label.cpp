// SPDX-License-Identifier: MIT
#include "responsive_label.h"
#include <QColor>

ResponsiveLabel::ResponsiveLabel(const QString& name, QWidget* parent)
    : ResponsiveLabel(name, QString(), parent) {}

ResponsiveLabel::ResponsiveLabel(const QString& name, const QString& colour, QWidget* parent)
    : QLabel(parent), m_roleName(name) {
    setText(name);

    QString bg = colour.isEmpty() ? QStringLiteral("#cccccc") : colour;
    QColor qc(bg);
    QColor border = qc.darker(150);

    setStyleSheet(QStringLiteral(
        "border: 1px solid %1; border-radius: 4px; "
        "background-color: %2; color: black;")
        .arg(border.name(), bg));
    setAlignment(Qt::AlignCenter);
}
