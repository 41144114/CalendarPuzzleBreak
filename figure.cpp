#include "figure.h"
#include "qdebug.h"

Figure::Figure(QList<QPoint> points)
{
    _pointsVariants.clear();
    _pointsVariants.append(points);

    QList<QPoint> tempFigure;
    for (auto point : points) tempFigure.append({-point.y(), point.x()});
    _pointsVariants.append(tempFigure);
    tempFigure.clear();
    for (auto point : points) tempFigure.append({-point.x(), -point.y()});
    _pointsVariants.append(tempFigure);
    tempFigure.clear();
    for (auto point : points) tempFigure.append({point.y(), -point.x()});
    _pointsVariants.append(tempFigure);
    tempFigure.clear();

    QList<QPoint> mirrorPoints;
    for (auto point : points) mirrorPoints.append({-point.x(), point.y()});
    _pointsVariants.append(mirrorPoints);

    for (auto mirrorPoints : points) tempFigure.append({-mirrorPoints.y(), mirrorPoints.x()});
    _pointsVariants.append(tempFigure);
    tempFigure.clear();
    for (auto mirrorPoints : points) tempFigure.append({-mirrorPoints.x(), -mirrorPoints.y()});
    _pointsVariants.append(tempFigure);
    tempFigure.clear();
    for (auto mirrorPoints : points) tempFigure.append({mirrorPoints.y(), -mirrorPoints.x()});
    _pointsVariants.append(tempFigure);
    tempFigure.clear();

    for (int i = 0; i < _pointsVariants.count(); i++)
    {
        auto figure = _pointsVariants.takeFirst();
        normalizeFigureCoordinates(figure);
        _pointsVariants.append(figure);
    }

    QList<QList<QPoint>> finalPointsVariants = {_pointsVariants.first()};

    for (int i = 0; i < _pointsVariants.count(); i++)
    {
        bool isDoublicate = false;
        for (int j = 0; j < finalPointsVariants.count(); j++)
        {
            if (_pointsVariants.at(i) == finalPointsVariants.at(j))
            {
                isDoublicate = true;
                break;
            }
        }
        if (isDoublicate == false)
            finalPointsVariants.append(_pointsVariants.at(i));
    }
    _pointsVariants = finalPointsVariants;

    qDebug() << _pointsVariants;
}

int Figure::variantsCount() { return _pointsVariants.count(); }

int Figure::pointsCount() { return _pointsVariants.first().count(); }

QList<QPoint> Figure::getFigureVariant(int variantIndex) { return _pointsVariants.at(variantIndex); }

QList<QPoint> Figure::getFigureCoordinates(int variantIndex, int pointIndex, QPoint offset)
{
    QList<QPoint> figureVariant = getFigureVariant(variantIndex);
    QPoint targetPoint = figureVariant.at(pointIndex);
    QPoint trueFigureOffset = targetPoint - offset;
    QList<QPoint> resultFigureCoordinates;
    for (auto point : figureVariant) resultFigureCoordinates.append(point - trueFigureOffset);
    return resultFigureCoordinates;
}

void Figure::normalizeFigureCoordinates(QList<QPoint>& figure)
{
    int minX = figure.first().x();
    int minY = figure.first().y();
    for (auto point : figure)
    {
        if (minX > point.x())
            minX = point.x();
        if (minY > point.y())
            minY = point.y();
    }

    QPoint offset(minX, minY);

    QList<QPoint> normalizedFigure;
    for (auto point : figure) normalizedFigure.append(point - offset);
    figure = normalizedFigure;
}
