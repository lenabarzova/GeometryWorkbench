
#include "geometry/hull.h"

#include <iostream>
#include <cmath>
#include <vector>

using geometry::Point;
using geometry::convexHull;

bool equalPoints(
    const Point& a,
    const Point& b
    ) {
    return std::abs(a.x - b.x) < 1e-9
           && std::abs(a.y - b.y) < 1e-9;
}

bool check(
    const std::vector<Point>& input,
    const std::vector<Point>& expected,
    const char* name
    ) {
    auto result = convexHull(input);

    bool ok =
        result.size() == expected.size();

    if (ok) {
        for (
            std::size_t i = 0;
            i < expected.size();
            ++i
            ) {
            if (!equalPoints(
                    result[i],
                    expected[i]
                    )) {
                ok = false;
                break;
            }
        }
    }

    std::cout
        << (ok ? "PASSED: " : "FAILED: ")
        << name
        << '\n';

    return ok;
}

int main()
{
    bool success = true;

    // 1. Пустое множество

    success &= check(
        {},
        {},
        "Empty input"
        );

    // 2. Одна точка

    success &= check(
        {{2, 3}},
        {{2, 3}},
        "Single point"
        );

    // 3. Две точки

    success &= check(
        {{4, 4}, {0, 0}},
        {{0, 0}, {4, 4}},
        "Two points"
        );

    // 4. Треугольник

    success &= check(
        {{2, 3}, {4, 0}, {0, 0}},
        {{0, 0}, {4, 0}, {2, 3}},
        "Triangle"
        );

    // 5. Квадрат с внутренней точкой

    success &= check(
        {
            {0, 0}, {4, 0},
            {4, 4}, {0, 4},
            {2, 2}
        },
        {
            {0, 0}, {4, 0},
            {4, 4}, {0, 4}
        },
        "Square with interior point"
        );

    // 6. Совпадающие точки

    success &= check(
        {
            {0, 0}, {0, 0},
            {4, 0}, {4, 0},
            {4, 4}, {0, 4},
            {2, 2}
        },
        {
            {0, 0}, {4, 0},
            {4, 4}, {0, 4}
        },
        "Duplicate points"
        );

    // 7. Горизонтальная прямая

    success &= check(
        {
            {3, 0}, {0, 0},
            {2, 0}, {5, 0}
        },
        {{0, 0}, {5, 0}},
        "Horizontal collinear points"
        );

    // 8. Вертикальная прямая

    success &= check(
        {
            {2, 3}, {2, 0},
            {2, 6}, {2, 2}
        },
        {{2, 0}, {2, 6}},
        "Vertical collinear points"
        );

    // 9. Все точки одинаковые

    success &= check(
        {{1, 1}, {1, 1}, {1, 1}},
        {{1, 1}},
        "All points identical"
        );

    // 10. Лишние точки на границе

    success &= check(
        {
            {0, 0}, {2, 0},
            {4, 0}, {4, 2},
            {4, 4}, {0, 4},
            {0, 2}, {2, 2}
        },
        {
            {0, 0}, {4, 0},
            {4, 4}, {0, 4}
        },
        "Points on polygon boundary"
        );

    return success ? 0 : 1;
}
