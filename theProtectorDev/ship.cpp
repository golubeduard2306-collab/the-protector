#include "ship.h"

Ship::Ship(int aX, int aY, int aWidth, int aHeight)
    : itsShip(aX, aY, aWidth, aHeight)
{

}

void Ship::updatePosition()
{
    itsXSpeed = itsRight - itsLeft;
    itsShip.translate(itsXSpeed, itsY);
}
