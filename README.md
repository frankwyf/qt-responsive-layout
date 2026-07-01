# Qt Responsive Layout

[English](#english) | [中文](#中文) | [日本語](#日本語)

---

## English

A **responsive layout engine** for Qt Widgets (C++17). Position and resize widgets declaratively based on container dimensions — like CSS media queries, but for native desktop apps.

### Features

- **Declarative rules** — Define widget positions with lambda-based geometry functions
- **Breakpoint system** — Built-in responsive breakpoints (XSmall / Small / Medium / Large / XLarge)
- **Qt5 & Qt6** — Compatible with both Qt 5.15+ and Qt 6.x
- **Lightweight** — Header + static library, zero external dependencies beyond Qt
- **Fully tested** — Comprehensive Qt Test suite with CI/CD

### Quick Start

```cpp
#include "responsive_layout.h"
#include "responsive_label.h"
#include <climits>

// Create layout
auto* layout = new ResponsiveLayout(this);

// Add a responsive rule: header is always full-width, 50px tall
layout->addLayoutRule({"header", {{0, INT_MAX, 0, INT_MAX,
    [](const QRect& r) { return QRect(r.x(), r.y(), r.width(), 50); }
}}});

// Sidebar: hidden on small screens, visible on large
layout->addLayoutRule({"sidebar", {
    {0, 599, 0, INT_MAX,
        [](const QRect&) { return QRect(-1, -1, 0, 0); }},
    {600, INT_MAX, 0, INT_MAX,
        [](const QRect& r) { return QRect(r.x(), r.y() + 50, r.width()/4, r.height() - 50); }}
}});

layout->addWidget(new ResponsiveLabel("header", "#6C63FF"));
layout->addWidget(new ResponsiveLabel("sidebar", "#43B97F"));
```

### Build

#### Prerequisites
- C++17 compiler (GCC 7+, Clang 5+, MSVC 2017+)
- CMake 3.16+
- Qt 5.15+ or Qt 6.x (Widgets module)

#### Build Steps

```bash
mkdir build && cd build
cmake -DCMAKE_PREFIX_PATH=/path/to/Qt ..
cmake --build .
ctest --output-on-failure
```

#### Open with Visual Studio `.sln` (Windows)

```powershell
cmake --preset vs2022-x64
start build/vs2022-x64/QtResponsiveLayout.sln
```

Or run:

```powershell
./open-sln.ps1
```

#### CMake Options

| Option | Default | Description |
|--------|---------|-------------|
| `BUILD_TESTS` | ON | Build unit tests |
| `BUILD_DEMO` | ON | Build demo application |

### Project Structure

```
src/
  layout_breakpoint.h      - Breakpoint enum and rule structs
  responsive_layout.h/cpp  - Custom QLayout with rule-based positioning
  responsive_label.h/cpp   - Styled QLabel with role name
demo/
  main.cpp                 - Demo entry point
  demo_window.h/cpp        - Example responsive window
  screenshot_generator.h/cpp - Automated screenshot capture
tests/
  test_layout.cpp          - Layout unit tests
  test_label.cpp           - Label unit tests
  test_breakpoint.cpp      - Breakpoint logic tests
```

### License

MIT — see [LICENSE](LICENSE)

---

## 中文

一个用于 Qt Widgets 的**响应式布局引擎**（C++17）。通过声明式规则根据容器尺寸自动调整控件位置和大小——类似 CSS 媒体查询，但用于原生桌面应用。

### 特性

- **声明式规则** — 使用 lambda 函数定义控件位置
- **断点系统** — 内置响应式断点（XSmall / Small / Medium / Large / XLarge）
- **Qt5 & Qt6** — 兼容 Qt 5.15+ 和 Qt 6.x
- **轻量级** — 头文件 + 静态库，除 Qt 外无额外依赖
- **完整测试** — 基于 Qt Test 的全覆盖测试套件与 CI/CD

### 快速开始

```bash
mkdir build && cd build
cmake -DCMAKE_PREFIX_PATH=/path/to/Qt ..
cmake --build .
ctest --output-on-failure
```

### 核心概念

**LayoutRule** — 定义一个布局规则，包含宽度/高度约束和几何计算函数：
```cpp
LayoutRule rule;
rule.minWidth = 600;    // 当容器宽度 >= 600 时生效
rule.maxWidth = INT_MAX;
rule.geometry = [](const QRect& r) {
    return QRect(r.x(), r.y(), r.width() / 4, r.height());
};
```

**WidgetLayout** — 将多个规则关联到一个命名控件，最后匹配的规则优先。

### 许可证

MIT — 详见 [LICENSE](LICENSE)

---

## 日本語

Qt Widgets 向けの**レスポンシブレイアウトエンジン**（C++17）。コンテナのサイズに基づいてウィジェットの位置とサイズを宣言的に定義します — CSSメディアクエリのようですが、ネイティブデスクトップアプリ用です。

### 特徴

- **宣言的ルール** — ラムダベースのジオメトリ関数でウィジェット位置を定義
- **ブレークポイントシステム** — 組み込みレスポンシブブレークポイント（XSmall / Small / Medium / Large / XLarge）
- **Qt5 & Qt6** — Qt 5.15+ と Qt 6.x の両方に対応
- **軽量** — ヘッダー + 静的ライブラリ、Qt以外の外部依存なし
- **完全テスト済み** — Qt Test による包括的テストスイートとCI/CD

### クイックスタート

```bash
mkdir build && cd build
cmake -DCMAKE_PREFIX_PATH=/path/to/Qt ..
cmake --build .
ctest --output-on-failure
```

### コアコンセプト

**LayoutRule** — 幅/高さの制約とジオメトリ計算関数を含むレイアウトルール：
```cpp
LayoutRule rule;
rule.minWidth = 600;    // コンテナ幅 >= 600 の場合に適用
rule.maxWidth = INT_MAX;
rule.geometry = [](const QRect& r) {
    return QRect(r.x(), r.y(), r.width() / 4, r.height());
};
```

**WidgetLayout** — 複数のルールを名前付きウィジェットに関連付け、最後にマッチしたルールが優先されます。

### ライセンス

MIT — [LICENSE](LICENSE) を参照
