
#include "point_adapter.h"

namespace geometry_qt {

geometry::Point toGeometry(
    const QPointF& point
    ) {
    return {
        point.x(),
        -point.y()
    };
}

QPointF toQt(
    const geometry::Point& point
    ) {
    return QPointF(
        point.x,
        -point.y
        );
}

}
