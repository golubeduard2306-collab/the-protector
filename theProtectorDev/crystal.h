// Fichier : crystal.h
#ifndef CRYSTAL_H
#define CRYSTAL_H

#include <QRectF>
#include <QPointF>    // Ajoutez QPointF pour que le compilateur le connaisse
#include "typeDef.h"

class Crystal
{
private:
    QRectF itsRect;
    CrystalType itsType;
    qreal ySpeed;
    const qreal gravity;

public:
    // Uniquement les déclarations (les signatures des fonctions)
    Crystal(QPointF position, CrystalType type);
    void updateCrystal();
    QRectF getRect() const;
    CrystalType getType() const;
};

#endif // CRYSTAL_H
