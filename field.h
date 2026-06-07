#ifndef FIELD_H
#define FIELD_H

#include "figure.h"
#include <QList>

class Field
{
public:
    Field(QList<QPoint> targets);
    bool setFigureToField(QList<QPoint> figure);
    void removeFigure(QList<QPoint> figure);
    QPoint getNextFreeField();

private:
    QMap<QPoint, bool> _fields;

    QList<QPoint> _freeFields;
    QList<QPoint> _notFreeFields;
};

#endif // FIELD_H
