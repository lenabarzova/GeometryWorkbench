
#include "intersectionwidget.h"
#include "geometry_qt/point_adapter.h"

#include <QPainter>
#include <QMouseEvent>
#include <QLineF>
#include <QColor>

IntersectionWidget::IntersectionWidget(
    QWidget* parent
    )
    : QWidget(parent)
{
    setMinimumSize(600, 450);
    setMouseTracking(true);
}

void IntersectionWidget::calculate()
{
    if (points.size() != 4) {
        emit resultChanged(
            "Необходимо поставить четыре точки"
            );
        return;
    }

    auto a = geometry_qt::toGeometry(points[0]);
    auto b = geometry_qt::toGeometry(points[1]);
    auto c = geometry_qt::toGeometry(points[2]);
    auto d = geometry_qt::toGeometry(points[3]);

    result = geometry::intersectSegments(
        a, b, c, d
        );

    hasResult = true;

    using Type = geometry::IntersectionType;

    if (result.type == Type::None) {
        emit resultChanged(
            "Отрезки не пересекаются"
            );
    }
    else if (result.type == Type::Point) {
        emit resultChanged(
            QString("Точка пересечения: (%1; %2)")
                .arg(result.first.x, 0, 'f', 2)
                .arg(result.first.y, 0, 'f', 2)
            );
    }
    else {
        emit resultChanged(
            "Отрезки накладываются друг на друга"
            );
    }

    update();
}

void IntersectionWidget::setOnline(
    bool enabled
    ) {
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

    emit resultChanged(
        "Поставьте точки A, B, C и D"
        );

    update();
}

int IntersectionWidget::findPoint(
    const QPointF& position
    ) const {
    for (int i = 0; i < points.size(); ++i) {
        if (QLineF(points[i], position).length()
            < 12) {
            return i;
        }
    }

    return -1;
}

void IntersectionWidget::mousePressEvent(
    QMouseEvent* event
    ) {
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

        if (points.size() == 1) {
            emit resultChanged(
                "Поставьте точку B"
                );
        }
        else if (points.size() == 2) {
            emit resultChanged(
                "Поставьте точку C"
                );
        }
        else if (points.size() == 3) {
            emit resultChanged(
                "Поставьте точку D"
                );
        }
        else {
            if (online) {
                calculate();
            }
            else {
                emit resultChanged(
                    "Нажмите Рассчитать"
                    );
            }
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

    points[draggedPoint] = event->position();

    if (online && points.size() == 4) {
        calculate();
    }
    else if (points.size() == 4) {
        hasResult = false;

        emit resultChanged(
            "Точки изменены. Нажмите Рассчитать"
            );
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

    // Координатная сетка
    painter.setPen(
        QPen(QColor("#e5e7eb"), 1)
        );

    for (int x = 0; x < width(); x += 25) {
        painter.drawLine(x, 0, x, height());
    }

    for (int y = 0; y < height(); y += 25) {
        painter.drawLine(0, y, width(), y);
    }

    // Первый отрезок AB
    if (points.size() >= 2) {
        painter.setPen(
            QPen(QColor("#2563eb"), 3)
            );

        painter.drawLine(
            points[0],
            points[1]
            );
    }

    // Второй отрезок CD
    if (points.size() == 4) {
        painter.setPen(
            QPen(QColor("#d97706"), 3)
            );

        painter.drawLine(
            points[2],
            points[3]
            );
    }

    // Результат пересечения
    if (hasResult) {
        using Type = geometry::IntersectionType;

        if (result.type == Type::Overlap) {
            QPointF p = geometry_qt::toQt(
                result.first
                );

            QPointF q = geometry_qt::toQt(
                result.second
                );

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
    }

    // Точки A, B, C и D
    const QString labels = "ABCD";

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

        painter.setPen(
            QColor("#111827")
            );

        painter.drawText(
            points[i] + QPointF(10, -10),
            QString(labels[i])
            );
    }

    // Зелёная точка пересечения
    if (hasResult &&
        result.type ==
            geometry::IntersectionType::Point) {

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

        painter.setPen(
            QColor("#16a34a")
            );

        painter.drawText(
            p + QPointF(12, -12),
            "P"
            );
    }
}
