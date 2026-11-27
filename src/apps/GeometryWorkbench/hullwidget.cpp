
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
    // Переводим координаты Qt
    // в математические координаты

    std::vector<geometry::Point> input;

    input.reserve(points.size());

    for (const QPointF& p : points) {
        input.push_back(
            geometry_qt::toGeometry(p)
            );
    }

    // Вызываем математический алгоритм

    hull = geometry::convexHull(input);

    hasResult = true;

    if (hull.empty()) {
        emit resultChanged(
            "Добавьте точки мышью"
            );
    }
    else if (hull.size() == 1) {
        emit resultChanged(
            "Оболочка состоит из одной точки"
            );
    }
    else if (hull.size() == 2) {
        emit resultChanged(
            "Оболочка представляет собой отрезок"
            );
    }
    else {
        emit resultChanged(
            QString(
                "Всего точек: %1 | "
                "Вершин оболочки: %2"
                )
                .arg(points.size())
                .arg(static_cast<int>(hull.size()))
            );
    }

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

    emit resultChanged(
        "Добавьте точки мышью"
        );

    update();
}

int HullWidget::findPoint(
    const QPointF& position
    ) const {
    for (
        int i = 0;
        i < points.size();
        ++i
        ) {
        if (
            QLineF(
                points[i],
                position
                ).length() < 12
            ) {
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

        emit resultChanged(
            QString(
                "Всего точек: %1. "
                "Нажмите Построить"
                ).arg(points.size())
            );

        update();
    }
}

void HullWidget::mousePressEvent(
    QMouseEvent* event
    ) {
    QPointF position = event->position();

    // Правая кнопка удаляет точку

    if (event->button() == Qt::RightButton) {

        int index = findPoint(position);

        if (index != -1) {
            points.removeAt(index);
            draggedPoint = -1;

            pointsChanged();
        }

        return;
    }

    // Левая кнопка добавляет
    // или перетаскивает точку

    if (event->button() != Qt::LeftButton) {
        return;
    }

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

    // 1. Координатная сетка

    painter.setPen(
        QPen(QColor("#e5e7eb"), 1)
        );

    for (int x = 0; x < width(); x += 25) {
        painter.drawLine(
            x, 0,
            x, height()
            );
    }

    for (int y = 0; y < height(); y += 25) {
        painter.drawLine(
            0, y,
            width(), y
            );
    }

    // 2. Рисуем выпуклую оболочку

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

    // 3. Рисуем все исходные точки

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

    // 4. Выделяем вершины оболочки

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
