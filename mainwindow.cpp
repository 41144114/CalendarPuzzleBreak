#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QDebug>
#include <QMessageBox>

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent), ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    for (int i = 0; i < ui->tableWidget->rowCount(); i++)
    {
        for (int j = 0; j < ui->tableWidget->columnCount(); j++)
            ui->tableWidget->setItem(i, j, new QTableWidgetItem(""));
    }
    clearField();

    int cellSize = 40;
    for (int i = 0; i < ui->tableWidget->rowCount(); i++) ui->tableWidget->setRowHeight(i, cellSize);
    for (int i = 0; i < ui->tableWidget->columnCount(); i++) ui->tableWidget->setColumnWidth(i, cellSize);
}

MainWindow::~MainWindow() { delete ui; }

void MainWindow::on_pushButton_clicked()
{
    clearField();
    _pSolver = new Solver(dateToTargetPoints());
    bool isOk = _pSolver->solve();
    if (isOk == false)
        QMessageBox::warning(this, "Внимание", "На этом наши полномочия всё");
    else
    {
        auto solutionStack = _pSolver->getSolution();
        for (auto figure : solutionStack)
        {
            QColor color(rand() % 255, rand() % 255, rand() % 255);
            for (auto cell : figure.realFigureCoordinates)
            {
                ui->tableWidget->item(cell.y(), cell.x())->setBackgroundColor(color);
            }
        }
    }
    delete _pSolver;
}

QList<QPoint> MainWindow::dateToTargetPoints()
{

    QDate date = ui->calendarWidget->selectedDate();
    // date.dayOfWeek()
    date.month();

    QPoint monthPoint((date.month() - 1) % 6, (date.month() - 1) / 6);
    QPoint dayPoint((date.day() - 1) % 7, 2 + (date.day() - 1) / 7);

    qDebug() << " dayPoint" << dayPoint;

    QMap<int, QPoint> dayOfWeekPoints = {{1, {3, 6}}, {2, {4, 6}}, {3, {5, 6}}, {4, {6, 6}},
                                         {5, {4, 7}}, {6, {5, 7}}, {7, {6, 7}}};

    QPoint dayOfWeekPoint(dayOfWeekPoints.value(date.dayOfWeek()));

    return {monthPoint, dayPoint, dayOfWeekPoint};
}

void MainWindow::clearField()
{
    for (int i = 0; i < ui->tableWidget->rowCount(); i++)
    {
        for (int j = 0; j < ui->tableWidget->columnCount(); j++) ui->tableWidget->item(i, j)->setBackground(Qt::white);
    }
    ui->tableWidget->item(0, 6)->setBackground(Qt::black);
    ui->tableWidget->item(1, 6)->setBackground(Qt::black);
    ui->tableWidget->item(7, 0)->setBackground(Qt::black);
    ui->tableWidget->item(7, 1)->setBackground(Qt::black);
    ui->tableWidget->item(7, 2)->setBackground(Qt::black);
    ui->tableWidget->item(7, 3)->setBackground(Qt::black);
}
