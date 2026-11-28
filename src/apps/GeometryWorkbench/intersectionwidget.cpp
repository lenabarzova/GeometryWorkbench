
#include "intersectionwidget.h"
#include "geometry_qt/point_adapter.h"

#include <QPainter>
#include <QMouseEvent>
#include <QLineF>
#include <QColor>

IntersectionWidget::IntersectionWidget(QWidget* parent)
    : QWidget(parent)
{
    setMinimumSize(600, 450);
    setMouseTracking(true);
}

void IntersectionWidget::calculate()
{
    if (points.size() != 4) {
        return;
    }

    auto a = geometry_qt::toGeometry(points[0]);
    auto b = geometry_qt::toGeometry(points[1]);
    auto c = geometry_qt::toGeometry(points[2]);
    auto d = geometry_qt::toGeometry(points[3]);

    result = geometry::intersectSegments(a, b, c, d);

    hasResult = true;

    using Type = geometry::IntersectionType;

    if (result.type == Type::None) {
        emit resultChanged(
            "Отрезки не пересекаются"
            );
    }
    else if (result.type == Type::Point) {
        emit resultChanged(
            "Точка пересечения"
            );
    }
    else {
        emit resultChanged(
            "Отрезки накладываются"
            );
    }

    update();
}

void IntersectionWidget::setOnline(bool enabled)
{
    online = enabled;

    if (online && points.size() == 4) {
        calculate();
    }
}

void IntersectionWidget::reset()
{
    points.clear();

    draggedPoint = -1;
    hasResult = false;

    emit resultChanged("");

    update();
}

int IntersectionWidget::findPoint(
    const QPointF& position
    ) const {
    for (int i = 0; i < points.size(); ++i) {
        if (QLineF(points[i], position).length() < 12) {
            return i;
        }
    }

    return -1;
}

void IntersectionWidget::mousePressEvent(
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

    if (points.size() < 4) {

        points.append(position);

        if (points.size() == 4 && online) {
            calculate();
        }

        update();
    }
}

void IntersectionWidget::mouseMoveEvent(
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

    if (points.size() == 4) {
        if (online) {
            calculate();
        }
        else {
            hasResult = false;
            emit resultChanged("");
        }
    }

    update();
}

void IntersectionWidget::mouseReleaseEvent(
    QMouseEvent* event
    ) {
    Q_UNUSED(event);

    draggedPoint = -1;
}

void IntersectionWidget::paintEvent(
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

        painter.setPen(
            QPen(QColor("#2563eb"), 3)
            );

        painter.drawLine(
            points[0],
            points[1]
            );
    }

    if (points.size() == 4) {

        painter.setPen(
            QPen(QColor("#d97706"), 3)
            );

        painter.drawLine(
            points[2],
            points[3]
            );
    }

    if (
        hasResult &&
        result.type == geometry::IntersectionType::Overlap
        ) {

        QPointF p = geometry_qt::toQt(result.first);
        QPointF q = geometry_qt::toQt(result.second);

        painter.setPen(
            QPen(
                QColor("#16a34a"),
                7,
                Qt::SolidLine,
                Qt::RoundCap
                )
            );

        painter.drawLine(p, q);
    }

    for (int i = 0; i < points.size(); ++i) {

        QColor color = i < 2
                           ? QColor("#2563eb")
                           : QColor("#d97706");

        painter.setBrush(color);
        painter.setPen(Qt::NoPen);

        painter.drawEllipse(
            points[i],
            7, 7
            );
    }

    if (
        hasResult &&
        result.type == geometry::IntersectionType::Point
        ) {

        QPointF p = geometry_qt::toQt(
            result.first
            );

        painter.setBrush(
            QColor("#16a34a")
            );

        painter.setPen(
            QPen(QColor("#ffffff"), 1)
            );

        painter.drawEllipse(p, 8, 8);
    }
}
