
#include "geometry/predicates.h"

#include <iostream>

using geometry::Point;
using geometry::orientation;

bool check(
    const Point& a,
    const Point& b,
    const Point& p,
    int expected,
    const char* name
    ) {
    int actual = orientation(a, b, p);

    if (actual != expected) {
        std::cerr
            << "FAILED: " << name
            << ", expected: " << expected
            << ", actual: " << actual
            << '\n';

        return false;
    }

    std::cout
        << "PASSED: " << name << '\n';

    return true;
}

int main()
{
    bool success = true;

    success &= check(
        {0, 0}, {4, 0}, {2, 3},
        1, "Left"
        );

    success &= check(
        {0, 0}, {4, 0}, {2, -3},
        -1, "Right"
        );

    success &= check(
        {0, 0}, {4, 0}, {2, 0},
        0, "Collinear"
        );

    success &= check(
        {0, 0}, {0, 4}, {-2, 2},
        1, "Vertical left"
        );

    success &= check(
        {4, 0}, {0, 0}, {2, 3},
        -1, "Reversed direction"
        );

    success &= check(
        {0, 0}, {4, 0}, {4, 0},
        0, "Point equals B"
        );

    success &= check(
        {0, 0}, {4, 0}, {8, 0},
        0, "Outside segment on line"
        );

    return success ? 0 : 1;
}
