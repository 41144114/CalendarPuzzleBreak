#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include "solver.h"
#include <QMainWindow>

QT_BEGIN_NAMESPACE
namespace Ui
{
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget* parent = nullptr);
    ~MainWindow();

private slots:
    void on_pushButton_clicked();

private:
    Ui::MainWindow* ui;
    Solver* _pSolver;
    QList<QPoint> dateToTargetPoints();
    void clearField();
};
#endif // MAINWINDOW_H
