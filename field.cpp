#include "field.h"

Field::Field(QList<QPoint> targets)
{
    for (int w = 0; w < 7; w++)
    {
        for (int h = 0; h < 8; h++)
        {
            _freeFields.append(QPoint(w, h));
        }
    }
    _freeFields.removeOne(QPoint(6, 0));
    _freeFields.removeOne(QPoint(6, 1));
    _freeFields.removeOne(QPoint(0, 7));
    _freeFields.removeOne(QPoint(1, 7));
    _freeFields.removeOne(QPoint(2, 7));
    _freeFields.removeOne(QPoint(3, 7));

    _notFreeFields.append(QPoint(6, 0));
    _notFreeFields.append(QPoint(6, 1));
    _notFreeFields.append(QPoint(0, 7));
    _notFreeFields.append(QPoint(1, 7));
    _notFreeFields.append(QPoint(2, 7));
    _notFreeFields.append(QPoint(3, 7));

    for (auto point : targets)
    {
        _notFreeFields.append(point);
        _freeFields.removeOne(point);
    };
}

bool Field::setFigureToField(QList<QPoint> figure)
{
    for (auto point : figure)
    {
        if (_freeFields.contains(point) == false)
            return false;
    }

    for (auto point : figure)
    {
        _notFreeFields.append(point);
        _freeFields.removeOne(point);
    }
    return true;
}

void Field::removeFigure(QList<QPoint> figure)
{
    for (auto point : figure)
    {
        _notFreeFields.removeOne(point);
        _freeFields.append(point);
    }
}

QPoint Field::getNextFreeField() { return _freeFields.first(); }
