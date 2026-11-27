
#pragma once

#include <QWidget>
#include <QPointF>
#include <QVector>

class QPaintEvent;
class QMouseEvent;

class OrientationWidget : public QWidget {
    Q_OBJECT

public:
    explicit OrientationWidget(
        QWidget* parent = nullptr
        );

    void setOnline(bool enabled);
    void calculate();
    void reset();

signals:
    void resultChanged(
        const QString& text
        );

protected:
    void paintEvent(
        QPaintEvent* event
        ) override;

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
    int result = 0;

    bool online = true;
    bool hasResult = false;

    int findPoint(
        const QPointF& position
        ) const;
};
