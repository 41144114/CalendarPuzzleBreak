#include "solver.h"
#include <QDebug>

Solver::Solver(QList<QPoint> targets) : _field(targets) { initializeFigures(); }

bool Solver::solve()
{
    if (_solutionStack.size() == _figures.size())
        return true;

    for (int figureIndex = 0; figureIndex < _figures.count(); figureIndex++)
    {
        // qDebug() << figureIndex;
        if (_useFiguresIndexes.contains(figureIndex))
            continue;

        for (int variantIndex = 0; variantIndex < _figures[figureIndex].variantsCount(); variantIndex++)
        {
            for (int pointIndex = 0; pointIndex < _figures[figureIndex].pointsCount(); pointIndex++)
            {
                QList<QPoint> realFigureCoordinates =
                    _figures[figureIndex].getFigureCoordinates(variantIndex, pointIndex, _field.getNextFreeField());
                bool isOk = _field.setFigureToField(realFigureCoordinates);
                // qDebug() << "try figure " << _field.getNextFreeField() << realFigureCoordinates << isOk;
                if (isOk)
                {
                    _solutionStack.push({figureIndex, variantIndex, pointIndex, realFigureCoordinates});
                    _useFiguresIndexes.append(figureIndex);
                    isOk = solve();
                    if (isOk == false)
                    {
                        auto solutionStep = _solutionStack.pop();
                        _useFiguresIndexes.removeOne(solutionStep.figureIndex);
                        _field.removeFigure(solutionStep.realFigureCoordinates);
                    }
                    else
                        return true;
                }
            }
        }
    }
    return false;
}

QStack<solutionStep> Solver::getSolution() { return _solutionStack; }

void Solver::printSolution()
{
    auto tempSolutionStack = _solutionStack;
    for (int i = 0; i < _solutionStack.size(); i++)
    {
        auto solutionStep = tempSolutionStack.pop();
        qDebug() << solutionStep.realFigureCoordinates;
    }
}

void Solver::initializeFigures()
{
    _figures.clear();
    _figures.append(Figure({QPoint(0, 0), QPoint(0, 1), QPoint(0, 2), QPoint(1, 1), QPoint(2, 1)})); //т
    _figures.append(Figure({QPoint(0, 0), QPoint(0, 1), QPoint(0, 2), QPoint(1, 0), QPoint(1, 2)})); //с
    _figures.append(Figure({QPoint(0, 0), QPoint(0, 1), QPoint(0, 2), QPoint(1, 0)}));               //г
    _figures.append(Figure({QPoint(0, 0), QPoint(0, 1), QPoint(0, 2), QPoint(0, 3), QPoint(1, 0)})); //Г (высокая)
    _figures.append(Figure({QPoint(0, 0), QPoint(0, 1), QPoint(0, 2), QPoint(1, 0), QPoint(2, 0)})); //Г (широкая)
    _figures.append(Figure({QPoint(0, 0), QPoint(0, 1), QPoint(0, 2), QPoint(1, 1), QPoint(1, 2)})); //b
    _figures.append(Figure({QPoint(0, 0), QPoint(0, 1), QPoint(0, 2), QPoint(0, 3)}));               //l
    _figures.append(Figure({QPoint(0, 0), QPoint(1, 0), QPoint(1, 1), QPoint(2, 1)}));               //z
    _figures.append(Figure({QPoint(0, 0), QPoint(1, 0), QPoint(1, 1), QPoint(1, 2), QPoint(2, 2)})); //Z
    _figures.append(Figure({QPoint(0, 0), QPoint(1, 0), QPoint(1, 1), QPoint(2, 1), QPoint(3, 1)})); //z.
}
