
#include "hullwidget.h"

#include "geometry/hull.h"
#include "geometry_qt/point_adapter.h"

#include <QPainter>
#include <QMouseEvent>
#include <QLineF>
#include <QColor>
#include <QPolygonF>

HullWidget::HullWidget(QWidget* parent)
    : QWidget(parent)
{
    setMinimumSize(600, 450);
    setMouseTracking(true);
}

void HullWidget::calculate()
{
    std::vector<geometry::Point> input;

    input.reserve(points.size());

    for (const QPointF& p : points) {
        input.push_back(
            geometry_qt::toGeometry(p)
            );
    }

    hull = geometry::convexHull(input);

    hasResult = true;

    update();
}

void HullWidget::setOnline(bool enabled)
{
    online = enabled;

    if (online) {
        calculate();
    }
}

void HullWidget::reset()
{
    points.clear();
    hull.clear();

    draggedPoint = -1;
    hasResult = false;

    update();
}

int HullWidget::findPoint(
    const QPointF& position
    ) const {
    for (int i = 0; i < points.size(); ++i) {
        if (QLineF(points[i], position).length() < 12) {
            return i;
        }
    }

    return -1;
}

void HullWidget::pointsChanged()
{
    if (online) {
        calculate();
    }
    else {
        hasResult = false;
        hull.clear();

        update();
    }
}

void HullWidget::mousePressEvent(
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

    points.append(position);

    pointsChanged();
}

void HullWidget::mouseMoveEvent(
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

    pointsChanged();
}

void HullWidget::mouseReleaseEvent(
    QMouseEvent* event
    ) {
    Q_UNUSED(event);

    draggedPoint = -1;
}

void HullWidget::paintEvent(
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

    if (hasResult && !hull.empty()) {

        QPolygonF polygon;

        for (const auto& p : hull) {
            polygon << geometry_qt::toQt(p);
        }

        painter.setPen(
            QPen(QColor("#16a34a"), 3)
            );

        painter.setBrush(
            QColor(22, 163, 74, 35)
            );

        if (polygon.size() >= 3) {

            painter.drawPolygon(polygon);

        }
        else if (polygon.size() == 2) {

            painter.drawLine(
                polygon[0],
                polygon[1]
                );
        }
    }

    for (const QPointF& p : points) {

        painter.setPen(Qt::NoPen);

        painter.setBrush(
            QColor("#2563eb")
            );

        painter.drawEllipse(
            p,
            5, 5
            );
    }

    if (hasResult) {

        painter.setPen(
            QPen(QColor("#ffffff"), 1)
            );

        painter.setBrush(
            QColor("#16a34a")
            );

        for (const auto& p : hull) {

            QPointF qtPoint =
                geometry_qt::toQt(p);

            painter.drawEllipse(
                qtPoint,
                7, 7
                );
        }
    }
}
