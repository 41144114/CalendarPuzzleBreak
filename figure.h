#ifndef FIGURE_H
#define FIGURE_H

#include <QList>
#include <QPoint>

class Figure
{
public:
    Figure(QList<QPoint> points);
    int variantsCount();
    int pointsCount();
    QList<QPoint> getFigureVariant(int variantIndex);
    QList<QPoint> getFigureCoordinates(int variantIndex, int pointIndex, QPoint offset);

private:
    QList<QList<QPoint>> _pointsVariants;
    void normalizeFigureCoordinates(QList<QPoint>& figure);
};

#endif // FIGURE_H
