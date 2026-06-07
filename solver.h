#ifndef SOLVER_H
#define SOLVER_H

#include "figure.h"
#include "qpoint.h"

#include "field.h"
#include <QStack>

struct solutionStep
{
    int figureIndex;
    int figureVariantIndex;
    int figurePointIndex;
    QList<QPoint> realFigureCoordinates;
};

class Solver
{
public:
    Solver(QList<QPoint> targets);
    bool solve();
    QStack<solutionStep> getSolution();
    void printSolution();

private:
    QList<Figure> _figures;
    Field _field;
    QList<int> _useFiguresIndexes;
    QStack<solutionStep> _solutionStack;
    void initializeFigures();
};

#endif // SOLVER_H
