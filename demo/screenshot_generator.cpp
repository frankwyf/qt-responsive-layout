// SPDX-License-Identifier: MIT
#include "screenshot_generator.h"
#include <QApplication>
#include <QPixmap>
#include <QFile>
#include <QDir>
#include <iostream>

ScreenshotGenerator::ScreenshotGenerator(const std::string& outputDir)
    : m_outputDir(outputDir) {}

void ScreenshotGenerator::showEvent(QShowEvent* event) {
    DemoWindow::showEvent(event);

    QDir().mkpath(QString::fromStdString(m_outputDir));

    m_sizes = {
        {320, 320}, {480, 320}, {320, 568},
        {768, 480}, {1024, 600}, {1280, 720}
    };

    m_timer = new QTimer(this);
    m_timer->setSingleShot(true);
    m_timer->setInterval(300);
    connect(m_timer, &QTimer::timeout, this, &ScreenshotGenerator::captureNext);
    m_timer->start();
}

void ScreenshotGenerator::captureNext() {
    if (m_sizes.empty()) {
        std::cout << "All screenshots captured." << std::endl;
        QApplication::quit();
        return;
    }

    QSize size = m_sizes.back();
    m_sizes.pop_back();
    resize(size);

    QTimer::singleShot(200, this, [this, size]() {
        QPixmap pixmap(this->size());
        this->render(&pixmap);

        QString filename = QString::fromStdString(m_outputDir) + "/" +
            QString("%1x%2.png").arg(size.width()).arg(size.height());

        QFile file(filename);
        if (file.open(QIODevice::WriteOnly)) {
            pixmap.save(&file, "PNG");
            std::cout << "  saved: " << filename.toStdString() << std::endl;
        }

        captureNext();
    });
}
