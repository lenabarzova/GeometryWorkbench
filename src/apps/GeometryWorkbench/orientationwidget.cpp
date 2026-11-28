
#include "orientationwidget.h"

#include "geometry/predicates.h"
#include "geometry_qt/point_adapter.h"

#include <QPainter>
#include <QMouseEvent>
#include <QLineF>
#include <QColor>
#include <QPolygonF>

#include <cmath>

OrientationWidget::OrientationWidget(QWidget* parent)
    : QWidget(parent)
{
    setMinimumSize(600, 450);
    setMouseTracking(true);
}

void OrientationWidget::calculate()
{
    if (points.size() != 3) {
        return;
    }

    if (QLineF(points[0], points[1]).length() < 1e-9) {
        hasResult = false;
        update();
        return;
    }

    auto a = geometry_qt::toGeometry(points[0]);
    auto b = geometry_qt::toGeometry(points[1]);
    auto p = geometry_qt::toGeometry(points[2]);

    result = geometry::orientation(a, b, p);

    hasResult = true;

    update();
}

void OrientationWidget::setOnline(bool enabled)
{
    online = enabled;

    if (online && points.size() == 3) {
        calculate();
    }
}

void OrientationWidget::reset()
{
    points.clear();

    draggedPoint = -1;
    result = 0;
    hasResult = false;

    update();
}

int OrientationWidget::findPoint(
    const QPointF& position
    ) const {
    for (int i = 0; i < points.size(); ++i) {
        if (QLineF(points[i], position).length() < 12) {
            return i;
        }
    }

    return -1;
}

void OrientationWidget::mousePressEvent(
    QMouseEvent* event
    ) {
    if (event->button() == Qt::RightButton) {
        reset();
        return;
    }

    if (event->button() != Qt::LeftButton) {
        return;
    }

    QPointF position = event->position();

    draggedPoint = findPoint(position);

    if (draggedPoint != -1) {
        return;
    }

    if (points.size() < 3) {
        points.append(position);

        if (points.size() == 3) {
            calculate();
        }

        update();
    }
}

void OrientationWidget::mouseMoveEvent(
    QMouseEvent* event
    ) {
    if (draggedPoint == -1) {
        return;
    }

    if (!(event->buttons() & Qt::LeftButton)) {
        draggedPoint = -1;
        return;
    }

    points[draggedPoint] = event->position();

    if (points.size() == 3) {
        if (online) {
            calculate();
        }
        else {
            hasResult = false;
        }
    }

    update();
}

void OrientationWidget::mouseReleaseEvent(
    QMouseEvent* event
    ) {
    Q_UNUSED(event);

    draggedPoint = -1;
}

void OrientationWidget::paintEvent(
    QPaintEvent* event
    ) {
    Q_UNUSED(event);

    QPainter painter(this);

    painter.setRenderHint(
        QPainter::Antialiasing
        );

    painter.fillRect(
        rect(),
        QColor("#ffffff")
        );

    painter.setPen(
        QPen(QColor("#e5e7eb"), 1)
        );

    for (int x = 0; x < width(); x += 25) {
        painter.drawLine(x, 0, x, height());
    }

    for (int y = 0; y < height(); y += 25) {
        painter.drawLine(0, y, width(), y);
    }

    if (points.size() >= 2) {
        QPointF a = points[0];
        QPointF b = points[1];

        QPointF direction = b - a;

        double length = std::hypot(
            direction.x(),
            direction.y()
            );

        if (length > 1e-9) {
            QPointF unit(
                direction.x() / length,
                direction.y() / length
                );

            double extension =
                std::hypot(width(), height()) * 2;

            painter.setPen(
                QPen(
                    QColor("#9ca3af"),
                    1,
                    Qt::DashLine
                    )
                );

            painter.drawLine(
                a - unit * extension,
                a + unit * extension
                );

            painter.setPen(
                QPen(QColor("#334155"), 2)
                );

            painter.drawLine(a, b);

            QPointF normal(
                -unit.y(),
                unit.x()
                );

            QPolygonF arrow;

            arrow << b
                  << b - unit * 15 + normal * 6
                  << b - unit * 15 - normal * 6;

            painter.setBrush(
                QColor("#334155")
                );

            painter.drawPolygon(arrow);
        }
    }

    for (int i = 0; i < points.size(); ++i) {

        QColor color("#2563eb");

        if (i == 2 && hasResult) {
            if (result == 1) {
                color = QColor("#16a34a");
            }
            else if (result == -1) {
                color = QColor("#dc2626");
            }
            else {
                color = QColor("#eab308");
            }
        }

        painter.setBrush(color);
        painter.setPen(Qt::NoPen);

        painter.drawEllipse(
            points[i],
            7, 7
            );
    }
}
