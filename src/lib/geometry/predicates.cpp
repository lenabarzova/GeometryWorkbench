
#include "predicates.h"

#include <cmath>

namespace geometry {

double crossProduct(
    const Point& a,
    const Point& b,
    const Point& p
    ) {
    double abx = b.x - a.x;
    double aby = b.y - a.y;

    double apx = p.x - a.x;
    double apy = p.y - a.y;

    return abx * apy - aby * apx;
}

int orientation(
    const Point& a,
    const Point& b,
    const Point& p
    ) {
    const double EPS = 1e-9;

    double value = crossProduct(a, b, p);

    if (std::abs(value) < EPS) {
        return 0;
    }

    if (value > 0) {
        return 1;
    }

    return -1;
}

}
