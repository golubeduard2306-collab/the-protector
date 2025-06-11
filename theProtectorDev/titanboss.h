#ifndef TITANBOSS_H
#define TITANBOSS_H
#include <QRectF>
#include <QDebug>
#include <cmath>
#include <QTimer>
#include "ship.h"

const int Groundlvl = 490;

class TitanBoss
{
private:
    QRectF itsTitanBoss;
    int itsY = 500;
    int itsX;
    float itsVy = sqrt(2 * itsGravity * 510);
    int itsVx = 0;
    double itsGravity = 1;
    int itsMaxHeight = 30;
    int health = 1;
    bool isClimb = true;
    bool isSeek = false;
    bool isHit = false;
public:
    TitanBoss();
    void updateBossPos(Ship* ship, QTimer* phaseTimer, QTimer* bossTimer);
    bool getIsClimb();
    bool getIsSeek();
    bool getIsHit() const;
    void setIsSeek(bool seekState);
    void setHitState(bool state);




    void takeDamage(int damageAmount);
    int getHealth() const;
    bool isDefeated() const;


    QRectF getItsTitanBoss();
};

#endif // TITANBOSS_H
