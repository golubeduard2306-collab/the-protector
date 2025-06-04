#include "bullet.h"

bullet::bullet(int aX, int aY)
    : itsBullet(aX, aY, width, height)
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
