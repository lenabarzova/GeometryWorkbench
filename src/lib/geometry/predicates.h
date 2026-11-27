
#pragma once

#include "point.h"

namespace geometry {

double crossProduct(
    const Point& a,
    const Point& b,
    const Point& p
    );

int orientation(
    const Point& a,
    const Point& b,
    const Point& p
    );

}
