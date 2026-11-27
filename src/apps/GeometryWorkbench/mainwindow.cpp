
#include "mainwindow.h"
#include "orientationwidget.h"
#include "intersectionwidget.h"

#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <QCheckBox>
#include <QLabel>
#include <QTabWidget>

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent)
{
    setWindowTitle("GeometryWorkbench");
    resize(900, 700);

    auto* tabs = new QTabWidget(this);

    setCentralWidget(tabs);

    auto* page = new QWidget(tabs);
    auto* layout = new QVBoxLayout(page);

    auto* title = new QLabel(
        "Задача 1. Предикат поворота",
        page
        );

    title->setStyleSheet(
        "font-size: 20px; font-weight: bold;"
        );

    auto* instruction = new QLabel(
        "Поставьте три точки: A, B и P. "
        "Точки можно перетаскивать мышью.",
        page
        );

    instruction->setWordWrap(true);

    auto* canvas = new OrientationWidget(page);

    auto* resultLabel = new QLabel(
        "Поставьте точки A, B и P",
        page
        );

    resultLabel->setStyleSheet(
        "font-size: 16px; font-weight: bold;"
        );

    auto* controls = new QHBoxLayout();

    auto* online = new QCheckBox(
        "Онлайн-пересчёт",
        page
        );

    online->setChecked(true);

    auto* calculateButton = new QPushButton(
        "Рассчитать",
        page
        );

    auto* resetButton = new QPushButton(
        "Сбросить",
        page
        );

    controls->addWidget(online);
    controls->addStretch();
    controls->addWidget(calculateButton);
    controls->addWidget(resetButton);

    layout->addWidget(title);
    layout->addWidget(instruction);
    layout->addWidget(canvas, 1);
    layout->addWidget(resultLabel);
    layout->addLayout(controls);

    tabs->addTab(
        page,
        "1. Предикат поворота"
        );

    connect(
        online,
        &QCheckBox::toggled,
        canvas,
        &OrientationWidget::setOnline
        );

    connect(
        calculateButton,
        &QPushButton::clicked,
        canvas,
        &OrientationWidget::calculate
        );

    connect(
        resetButton,
        &QPushButton::clicked,
        canvas,
        &OrientationWidget::reset
        );

    connect(
        canvas,
        &OrientationWidget::resultChanged,
        resultLabel,
        &QLabel::setText
        );



    // Task 2: Segment intersection

    auto* intersectionPage = new QWidget(tabs);

    auto* intersectionLayout =
        new QVBoxLayout(intersectionPage);

    auto* intersectionTitle = new QLabel(
        "Задача 2. Пересечение двух отрезков",
        intersectionPage
        );

    intersectionTitle->setStyleSheet(
        "font-size: 20px; font-weight: bold;"
        );

    auto* intersectionInstruction = new QLabel(
        "Поставьте точки A, B, C и D. "
        "Перетаскивайте точки мышью.",
        intersectionPage
        );

    intersectionInstruction->setWordWrap(true);

    auto* intersectionCanvas =
        new IntersectionWidget(intersectionPage);

    auto* intersectionResult = new QLabel(
        "Поставьте точки A, B, C и D",
        intersectionPage
        );

    intersectionResult->setStyleSheet(
        "font-size: 16px; font-weight: bold;"
        );

    auto* intersectionControls =
        new QHBoxLayout();

    auto* intersectionOnline = new QCheckBox(
        "Онлайн-пересчёт",
        intersectionPage
        );

    intersectionOnline->setChecked(true);

    auto* intersectionCalculate = new QPushButton(
        "Рассчитать",
        intersectionPage
        );

    auto* intersectionReset = new QPushButton(
        "Сбросить",
        intersectionPage
        );

    intersectionControls->addWidget(
        intersectionOnline
        );

    intersectionControls->addStretch();

    intersectionControls->addWidget(
        intersectionCalculate
        );

    intersectionControls->addWidget(
        intersectionReset
        );

    intersectionLayout->addWidget(
        intersectionTitle
        );

    intersectionLayout->addWidget(
        intersectionInstruction
        );

    intersectionLayout->addWidget(
        intersectionCanvas, 1
        );

    intersectionLayout->addWidget(
        intersectionResult
        );

    intersectionLayout->addLayout(
        intersectionControls
        );

    tabs->addTab(
        intersectionPage,
        "2. Пересечение отрезков"
        );

    connect(
        intersectionOnline,
        &QCheckBox::toggled,
        intersectionCanvas,
        &IntersectionWidget::setOnline
        );

    connect(
        intersectionCalculate,
        &QPushButton::clicked,
        intersectionCanvas,
        &IntersectionWidget::calculate
        );

    connect(
        intersectionReset,
        &QPushButton::clicked,
        intersectionCanvas,
        &IntersectionWidget::reset
        );

    connect(
        intersectionCanvas,
        &IntersectionWidget::resultChanged,
        intersectionResult,
        &QLabel::setText
        );


}
