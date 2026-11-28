
#include "mainwindow.h"
#include "orientationwidget.h"
#include "intersectionwidget.h"
#include "hullwidget.h"

#include <QTabWidget>
#include <QVBoxLayout>
#include <QLabel>

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent)
{
    setWindowTitle("GeometryWorkbench");
    resize(900, 650);

    auto* tabs = new QTabWidget(this);
    setCentralWidget(tabs);

    // Task 1

    auto* orientationCanvas =
        new OrientationWidget(tabs);

    orientationCanvas->setOnline(true);

    tabs->addTab(orientationCanvas, "1");

    // Task 2

    auto* intersectionPage = new QWidget(tabs);

    auto* intersectionLayout =
        new QVBoxLayout(intersectionPage);

    auto* intersectionCanvas =
        new IntersectionWidget(intersectionPage);

    auto* intersectionResult =
        new QLabel("", intersectionPage);

    intersectionCanvas->setOnline(true);

    intersectionLayout->addWidget(
        intersectionCanvas, 1
        );

    intersectionLayout->addWidget(
        intersectionResult
        );

    connect(
        intersectionCanvas,
        &IntersectionWidget::resultChanged,
        intersectionResult,
        [intersectionResult](const QString& text) {

            if (text == "Отрезки не пересекаются") {
                intersectionResult->setText(
                    "Нет пересечения"
                    );
            }
            else if (
                text.startsWith("Точка пересечения") ||
                text.startsWith("Отрезки накладываются")
                ) {
                intersectionResult->setText(
                    "Есть пересечение"
                    );
            }
            else {
                intersectionResult->clear();
            }
        }
        );

    tabs->addTab(intersectionPage, "2");

    // Task 5

    auto* hullCanvas = new HullWidget(tabs);

    hullCanvas->setOnline(true);

    tabs->addTab(hullCanvas, "5");
}
