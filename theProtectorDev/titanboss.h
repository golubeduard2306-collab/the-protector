#ifndef TITANBOSS_H
#define TITANBOSS_H
#include <QRectF>
#include <cmath>
#include "ship.h"

const int Groundlvl = 540;

class TitanBoss
{
private:
    QRectF itsTitanBoss;
    int itsY = 500;
    int itsX;
    float itsVy = sqrt(2 * itsGravity * 510);
    int itsVx = 0;
    double itsGravity = 9.81;
    int itsMaxHeight = 30;
    bool isClimb = true;
    bool isSeek = false;
public:
    TitanBoss();
    void updateBossPos(Ship* ship);
    QRectF getItsTitanBoss();
};

#endif // TITANBOSS_H
