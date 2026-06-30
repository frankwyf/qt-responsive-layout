// SPDX-License-Identifier: MIT
#include <QtTest>
#include "layout_breakpoint.h"

class TestBreakpoint : public QObject {
    Q_OBJECT

private slots:
    void testBreakpointClassification();
    void testLayoutRuleMatches();
    void testLayoutRuleNoMatch();
    void testWidgetLayoutResolve();
    void testWidgetLayoutNoRule();
    void testMultipleRulesLastWins();
};

void TestBreakpoint::testBreakpointClassification() {
    QCOMPARE(getBreakpoint(300), Breakpoint::XSmall);
    QCOMPARE(getBreakpoint(400), Breakpoint::Small);
    QCOMPARE(getBreakpoint(500), Breakpoint::Small);
    QCOMPARE(getBreakpoint(600), Breakpoint::Medium);
    QCOMPARE(getBreakpoint(800), Breakpoint::Large);
    QCOMPARE(getBreakpoint(1024), Breakpoint::XLarge);
    QCOMPARE(getBreakpoint(1920), Breakpoint::XLarge);
}

void TestBreakpoint::testLayoutRuleMatches() {
    LayoutRule rule;
    rule.minWidth = 400;
    rule.maxWidth = 799;
    rule.geometry = [](const QRect& r) { return QRect(0, 0, r.width(), 50); };

    QVERIFY(rule.matches(QRect(0, 0, 500, 400)));
    QVERIFY(!rule.matches(QRect(0, 0, 300, 400)));
    QVERIFY(!rule.matches(QRect(0, 0, 800, 400)));
}

void TestBreakpoint::testLayoutRuleNoMatch() {
    LayoutRule rule;
    rule.minWidth = 600;
    rule.minHeight = 400;
    rule.geometry = [](const QRect& r) { return QRect(0, 0, r.width(), r.height()); };

    QVERIFY(!rule.matches(QRect(0, 0, 500, 500)));
    QVERIFY(!rule.matches(QRect(0, 0, 700, 300)));
    QVERIFY(rule.matches(QRect(0, 0, 700, 500)));
}

void TestBreakpoint::testWidgetLayoutResolve() {
    WidgetLayout wl;
    wl.name = "test";
    wl.rules.push_back({0, INT_MAX, 0, INT_MAX,
        [](const QRect& r) { return QRect(0, 0, r.width(), 100); }});

    QRect result = wl.resolve(QRect(0, 0, 800, 600));
    QCOMPARE(result, QRect(0, 0, 800, 100));
}

void TestBreakpoint::testWidgetLayoutNoRule() {
    WidgetLayout wl;
    wl.name = "empty";
    QRect result = wl.resolve(QRect(0, 0, 800, 600));
    QCOMPARE(result, QRect(-1, -1, 0, 0));
}

void TestBreakpoint::testMultipleRulesLastWins() {
    WidgetLayout wl;
    wl.name = "multi";
    // Default rule
    wl.rules.push_back({0, INT_MAX, 0, INT_MAX,
        [](const QRect& r) { return QRect(0, 0, r.width(), 50); }});
    // Override for large screens
    wl.rules.push_back({800, INT_MAX, 0, INT_MAX,
        [](const QRect& r) { return QRect(0, 0, r.width() / 2, 80); }});

    // Small screen: uses first rule
    QRect small = wl.resolve(QRect(0, 0, 400, 600));
    QCOMPARE(small, QRect(0, 0, 400, 50));

    // Large screen: uses second (last matching) rule
    QRect large = wl.resolve(QRect(0, 0, 1000, 600));
    QCOMPARE(large, QRect(0, 0, 500, 80));
}

QTEST_MAIN(TestBreakpoint)
#include "test_breakpoint.moc"
