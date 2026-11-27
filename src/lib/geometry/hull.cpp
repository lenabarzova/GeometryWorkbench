
#include "hull.h"
#include "predicates.h"

#include <algorithm>

namespace geometry {

std::vector<Point> convexHull(
    std::vector<Point> points
    ) {
    // 1. Сортируем точки по X, затем по Y
    std::sort(
        points.begin(),
        points.end(),
        [](const Point& a, const Point& b) {
            if (a.x != b.x) {
                return a.x < b.x;
            }

            return a.y < b.y;
        }
        );

    // 2. Удаляем одинаковые точки
    points.erase(
        std::unique(
            points.begin(),
            points.end(),
            [](const Point& a, const Point& b) {
                return a.x == b.x
                       && a.y == b.y;
            }
            ),
        points.end()
        );

    // 3. Особые случаи
    if (points.size() <= 2) {
        return points;
    }

    // 4. Строим нижнюю оболочку
    std::vector<Point> lower;

    for (const Point& p : points) {

        while (
            lower.size() >= 2 &&
            orientation(
                lower[lower.size() - 2],
                lower.back(),
                p
                ) <= 0
            ) {
            lower.pop_back();
        }

        lower.push_back(p);
    }

    // 5. Строим верхнюю оболочку
    std::vector<Point> upper;

    for (
        auto it = points.rbegin();
        it != points.rend();
        ++it
        ) {
        const Point& p = *it;

        while (
            upper.size() >= 2 &&
            orientation(
                upper[upper.size() - 2],
                upper.back(),
                p
                ) <= 0
            ) {
            upper.pop_back();
        }

        upper.push_back(p);
    }

    // 6. Убираем повторяющиеся крайние точки
    lower.pop_back();
    upper.pop_back();

    // 7. Объединяем две оболочки
    lower.insert(
        lower.end(),
        upper.begin(),
        upper.end()
        );

    return lower;
}

}
