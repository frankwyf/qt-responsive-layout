// SPDX-License-Identifier: MIT
#ifndef QT_RESPONSIVE_LABEL_H
#define QT_RESPONSIVE_LABEL_H

#include <QLabel>
#include <QString>

/**
 * @brief A styled QLabel that automatically applies background color.
 */
class ResponsiveLabel : public QLabel {
    Q_OBJECT
public:
    explicit ResponsiveLabel(const QString& name, QWidget* parent = nullptr);
    ResponsiveLabel(const QString& name, const QString& colour, QWidget* parent = nullptr);

    QString roleName() const { return m_roleName; }

private:
    QString m_roleName;
};

#endif // QT_RESPONSIVE_LABEL_H
