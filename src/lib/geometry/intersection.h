#pragma once

#include "point.h"

namespace geometry {

enum class IntersectionType {
    None,
    Point,
    Overlap
};

struct IntersectionResult {
    IntersectionType type;

    Point first;
    Point second;
};

bool onSegment(
    const Point& a,
    const Point& b,
    const Point& p
    );

IntersectionResult intersectSegments(
    const Point& a,
    const Point& b,
    const Point& c,
    const Point& d
    );

}
