// SPDX-License-Identifier: MIT
#include <QtTest>
#include <QApplication>
#include "responsive_layout.h"
#include "responsive_label.h"

class TestLayout : public QObject {
    Q_OBJECT

private slots:
    void testAddWidget();
    void testCount();
    void testTakeAt();
    void testMinimumSize();
    void testSetGeometry();
    void testRuleBasedPositioning();
};

void TestLayout::testAddWidget() {
    QWidget container;
    auto* layout = new ResponsiveLayout(&container);
    auto* label = new ResponsiveLabel("test", "#ff0000");
    layout->addWidget(label);
    QCOMPARE(layout->count(), 1);
}

void TestLayout::testCount() {
    QWidget container;
    auto* layout = new ResponsiveLayout(&container);
    QCOMPARE(layout->count(), 0);
    layout->addWidget(new ResponsiveLabel("a", "#ff0000"));
    layout->addWidget(new ResponsiveLabel("b", "#00ff00"));
    QCOMPARE(layout->count(), 2);
}

void TestLayout::testTakeAt() {
    QWidget container;
    auto* layout = new ResponsiveLayout(&container);
    layout->addWidget(new ResponsiveLabel("x", "#0000ff"));
    QCOMPARE(layout->count(), 1);
    QLayoutItem* item = layout->takeAt(0);
    QVERIFY(item != nullptr);
    QCOMPARE(layout->count(), 0);
    delete item->widget();
    delete item;
}

void TestLayout::testMinimumSize() {
    QWidget container;
    auto* layout = new ResponsiveLayout(&container);
    QCOMPARE(layout->minimumSize(), QSize(320, 320));
}

void TestLayout::testSetGeometry() {
    QWidget container;
    container.resize(800, 600);
    auto* layout = new ResponsiveLayout(&container);

    auto* label = new ResponsiveLabel("header", "#ff0000");
    layout->addWidget(label);

    layout->addLayoutRule({"header", {{0, INT_MAX, 0, INT_MAX,
        [](const QRect& r) { return QRect(r.x(), r.y(), r.width(), 50); }
    }}});

    layout->setGeometry(QRect(0, 0, 800, 600));
    QCOMPARE(label->geometry(), QRect(0, 0, 800, 50));
}

void TestLayout::testRuleBasedPositioning() {
    QWidget container;
    auto* layout = new ResponsiveLayout(&container);
    auto* label = new ResponsiveLabel("sidebar", "#00ff00");
    layout->addWidget(label);

    // Hidden when width < 600, visible otherwise
    layout->addLayoutRule({"sidebar", {
        {0, 599, 0, INT_MAX,
            [](const QRect&) { return QRect(-1, -1, 0, 0); }},
        {600, INT_MAX, 0, INT_MAX,
            [](const QRect& r) { return QRect(r.x(), r.y(), r.width() / 4, r.height()); }}
    }});

    // Small container - sidebar hidden
    layout->setGeometry(QRect(0, 0, 400, 600));
    QCOMPARE(label->geometry(), QRect(-1, -1, 0, 0));

    // Large container - sidebar visible
    layout->setGeometry(QRect(0, 0, 800, 600));
    QCOMPARE(label->geometry(), QRect(0, 0, 200, 600));
}

QTEST_MAIN(TestLayout)
#include "test_layout.moc"
