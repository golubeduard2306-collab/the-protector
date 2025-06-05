#include "bullet.h"

bullet::bullet(int aX, int aY)
    : itsBullet(aX, aY, 2, 4)
{

}

void bullet::updateBullet()
{
    itsBullet.translate(0, itsYSpeed);

}

QRect bullet::getRect()
{
    return itsBullet;
}
