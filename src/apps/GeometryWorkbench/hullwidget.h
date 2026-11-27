
#pragma once

#include <QWidget>
#include <QPointF>
#include <QVector>
#include <QString>

#include "geometry/point.h"

#include <vector>

class QPaintEvent;
class QMouseEvent;

class HullWidget : public QWidget {
    Q_OBJECT

public:
    explicit HullWidget(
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

    std::vector<geometry::Point> hull;

    int draggedPoint = -1;

    bool online = true;
    bool hasResult = false;

    int findPoint(
        const QPointF& position
        ) const;

    void pointsChanged();
};
