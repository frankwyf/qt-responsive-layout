// SPDX-License-Identifier: MIT
#ifndef SCREENSHOT_GENERATOR_H
#define SCREENSHOT_GENERATOR_H

#include "demo_window.h"
#include <QTimer>
#include <vector>
#include <string>

class ScreenshotGenerator : public DemoWindow {
    Q_OBJECT
public:
    explicit ScreenshotGenerator(const std::string& outputDir);

private slots:
    void captureNext();

private:
    void showEvent(QShowEvent* event) override;
    std::vector<QSize> m_sizes;
    std::string m_outputDir;
    QTimer* m_timer = nullptr;
};

#endif // SCREENSHOT_GENERATOR_H
