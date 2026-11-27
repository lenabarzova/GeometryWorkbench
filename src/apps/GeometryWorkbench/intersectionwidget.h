
#pragma once

#include <QWidget>
#include <QPointF>
#include <QVector>
#include <QString>

#include "geometry/intersection.h"

class QPaintEvent;
class QMouseEvent;

class IntersectionWidget : public QWidget {
    Q_OBJECT

public:
    explicit IntersectionWidget(
        QWidget* parent = nullptr
        );

    void calculate();
    void reset();
    void setOnline(bool enabled);

signals:
    void resultChanged(const QString& text);

protected:
    void paintEvent(QPaintEvent* event) override;

    void mousePressEvent(
        QMouseEvent* event
        ) override;

    void mouseMoveEvent(
        QMouseEvent* event
        ) override;

    void mouseReleaseEvent(
        QMouseEvent* event
        ) override;

private:
    QVector<QPointF> points;

    int draggedPoint = -1;

    bool online = true;
    bool hasResult = false;

    geometry::IntersectionResult result {
        geometry::IntersectionType::None,
        {0, 0},
        {0, 0}
    };

    int findPoint(const QPointF& position) const;
};
