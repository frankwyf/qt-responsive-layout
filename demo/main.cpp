// SPDX-License-Identifier: MIT
#include "demo_window.h"
#include "screenshot_generator.h"
#include <QApplication>
#include <iostream>
#include <string>

int main(int argc, char* argv[]) {
    std::cout << "Qt version: " << QT_VERSION_STR << std::endl;

    QApplication app(argc, argv);

    if (argc == 3 && std::string(argv[1]) == "screenshot") {
        std::string outputDir(argv[2]);
        ScreenshotGenerator generator(outputDir);
        generator.show();
        return app.exec();
    }

    DemoWindow window;
    window.show();
    return app.exec();
}
