// SPDX-License-Identifier: MIT
#include <QtTest>
#include <QApplication>
#include "responsive_label.h"

class TestLabel : public QObject {
    Q_OBJECT

private slots:
    void testCreation();
    void testRoleName();
    void testCustomColor();
    void testDefaultColor();
    void testAlignment();
};

void TestLabel::testCreation() {
    ResponsiveLabel label("test_widget", "#aabbcc");
    QCOMPARE(label.text(), QString("test_widget"));
}

void TestLabel::testRoleName() {
    ResponsiveLabel label("my_role", "#112233");
    QCOMPARE(label.roleName(), QString("my_role"));
}

void TestLabel::testCustomColor() {
    ResponsiveLabel label("colored", "#ff0000");
    QString style = label.styleSheet();
    QVERIFY(style.contains("#ff0000"));
}

void TestLabel::testDefaultColor() {
    ResponsiveLabel label("default_color");
    QString style = label.styleSheet();
    QVERIFY(style.contains("#cccccc"));
}

void TestLabel::testAlignment() {
    ResponsiveLabel label("centered", "#00ff00");
    QVERIFY(label.alignment().testFlag(Qt::AlignCenter));
}

QTEST_MAIN(TestLabel)
#include "test_label.moc"
