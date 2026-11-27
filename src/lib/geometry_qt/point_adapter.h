
#pragma once

#include <QPointF>

#include "geometry/point.h"

namespace geometry_qt {

geometry::Point toGeometry(
    const QPointF& point
    );

QPointF toQt(
    const geometry::Point& point
    );

}
