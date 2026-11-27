
#include "intersection.h"
#include "predicates.h"

#include <algorithm>
#include <cmath>
#include <vector>

namespace geometry {

constexpr double EPS = 1e-9;

static bool samePoint(
    const Point& a,
    const Point& b
    ) {
    return std::abs(a.x - b.x) < EPS
           && std::abs(a.y - b.y) < EPS;
}

bool onSegment(
    const Point& a,
    const Point& b,
    const Point& p
    ) {
    if (orientation(a, b, p) != 0) {
        return false;
    }

    return p.x >= std::min(a.x, b.x) - EPS
           && p.x <= std::max(a.x, b.x) + EPS
           && p.y >= std::min(a.y, b.y) - EPS
           && p.y <= std::max(a.y, b.y) + EPS;
}

IntersectionResult intersectSegments(
    const Point& a,
    const Point& b,
    const Point& c,
    const Point& d
    ) {
    int o1 = orientation(a, b, c);
    int o2 = orientation(a, b, d);

    int o3 = orientation(c, d, a);
    int o4 = orientation(c, d, b);

    // Обычное пересечение
    if (o1 * o2 < 0 && o3 * o4 < 0) {
        double rx = b.x - a.x;
        double ry = b.y - a.y;

        double sx = d.x - c.x;
        double sy = d.y - c.y;

        double denominator =
            rx * sy - ry * sx;

        double t =
            ((c.x - a.x) * sy
             - (c.y - a.y) * sx)
            / denominator;

        Point p {
            a.x + t * rx,
            a.y + t * ry
        };

        return {
            IntersectionType::Point,
            p,
            p
        };
    }

    // Касание и коллинеарное наложение
    std::vector<Point> common;

    auto addUnique = [&](const Point& p) {
        for (const Point& q : common) {
            if (samePoint(p, q)) {
                return;
            }
        }

        common.push_back(p);
    };

    if (onSegment(c, d, a)) {
        addUnique(a);
    }

    if (onSegment(c, d, b)) {
        addUnique(b);
    }

    if (onSegment(a, b, c)) {
        addUnique(c);
    }

    if (onSegment(a, b, d)) {
        addUnique(d);
    }

    // Нет общих точек
    if (common.empty()) {
        return {
            IntersectionType::None,
            {0, 0},
            {0, 0}
        };
    }

    // Одна общая точка
    if (common.size() == 1) {
        return {
            IntersectionType::Point,
            common[0],
            common[0]
        };
    }

    // Общий отрезок:
    // сортируем точки и берём крайние
    std::sort(
        common.begin(),
        common.end(),
        [](const Point& p, const Point& q) {
            if (p.x != q.x) {
                return p.x < q.x;
            }

            return p.y < q.y;
        }
        );

    return {
        IntersectionType::Overlap,
        common.front(),
        common.back()
    };
}

}
