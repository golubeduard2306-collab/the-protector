#ifndef BULLET_H
#define BULLET_H
#include <QRect>
#include "ship.h"

class bullet
{
private:
    QRect itsBullet;
    int width  = 2;
    int height = 4;
    int itsDamage;
    int itsYSpeed = 2;



public:
    bullet(int aX, int aY);
    void updateBullet();
    QRect getRect();
};

#endif // BULLET_H
