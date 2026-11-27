
#include "geometry/intersection.h"

#include <iostream>
#include <cmath>

using namespace geometry;

bool equalPoints(
    const Point& a,
    const Point& b
    ) {
    return std::abs(a.x - b.x) < 1e-9
           && std::abs(a.y - b.y) < 1e-9;
}

bool check(
    const Point& a,
    const Point& b,
    const Point& c,
    const Point& d,
    IntersectionType expectedType,
    Point expectedFirst,
    Point expectedSecond,
    const char* name
    ) {
    IntersectionResult result =
        intersectSegments(a, b, c, d);

    bool ok = result.type == expectedType;

    if (expectedType == IntersectionType::Point) {
        ok = ok && equalPoints(
                 result.first,
                 expectedFirst
                 );
    }

    if (expectedType == IntersectionType::Overlap) {
        ok = ok
             && equalPoints(
                 result.first,
                 expectedFirst
                 )
             && equalPoints(
                 result.second,
                 expectedSecond
                 );
    }

    std::cout
        << (ok ? "PASSED: " : "FAILED: ")
        << name
        << '\n';

    return ok;
}

int main()
{
    using Type = IntersectionType;

    bool success = true;

    success &= check(
        {0, 0}, {4, 4},
        {0, 4}, {4, 0},
        Type::Point,
        {2, 2}, {2, 2},
        "Crossing segments"
        );

    success &= check(
        {0, 0}, {4, 0},
        {0, 2}, {4, 2},
        Type::None,
        {0, 0}, {0, 0},
        "Parallel segments"
        );

    success &= check(
        {0, 0}, {2, 0},
        {3, 0}, {5, 0},
        Type::None,
        {0, 0}, {0, 0},
        "Disjoint collinear segments"
        );

    success &= check(
        {0, 0}, {2, 2},
        {2, 2}, {4, 0},
        Type::Point,
        {2, 2}, {2, 2},
        "Endpoint touching"
        );

    success &= check(
        {0, 0}, {5, 0},
        {3, 0}, {7, 0},
        Type::Overlap,
        {3, 0}, {5, 0},
        "Partial overlap"
        );

    success &= check(
        {0, 0}, {10, 0},
        {3, 0}, {7, 0},
        Type::Overlap,
        {3, 0}, {7, 0},
        "Contained segment"
        );

    success &= check(
        {0, 0}, {4, 0},
        {4, 0}, {0, 0},
        Type::Overlap,
        {0, 0}, {4, 0},
        "Identical reversed segments"
        );

    success &= check(
        {2, 2}, {2, 2},
        {0, 0}, {4, 4},
        Type::Point,
        {2, 2}, {2, 2},
        "Degenerate segment"
        );

    success &= check(
        {2, 0}, {2, 6},
        {2, 3}, {2, 8},
        Type::Overlap,
        {2, 3}, {2, 6},
        "Vertical overlap"
        );

    success &= check(
        {0, 0}, {4, 0},
        {2, 0}, {2, 3},
        Type::Point,
        {2, 0}, {2, 0},
        "T-junction"
        );

    return success ? 0 : 1;
}
