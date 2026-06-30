// SPDX-License-Identifier: MIT
#ifndef DEMO_WINDOW_H
#define DEMO_WINDOW_H

#include <QWidget>

class DemoWindow : public QWidget {
    Q_OBJECT
public:
    explicit DemoWindow(QWidget* parent = nullptr);

private:
    void buildLayout();
};

#endif // DEMO_WINDOW_H
