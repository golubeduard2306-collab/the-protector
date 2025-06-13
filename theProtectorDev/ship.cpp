#include "ship.h"

Ship::Ship(int aX, int aY, int aWidth, int aHeight, int levelWidth)
    : itsShip(aX, aY, aWidth, aHeight), itsLevelWidth(levelWidth)
{

}

void Ship::updatePosition()
{
    itsXSpeed = (itsRight - itsLeft);
    if((itsShip.x() + itsXSpeed) > 0 && ((itsShip.x() + itsXSpeed) < (itsLevelWidth - 40)))
    {
        itsShip.translate(itsXSpeed, 0);
    }
}

/**
 * @brief Set the flag for moving right.
 *
 * @param enable Boolean flag to enable or disable moving right.
 */
void Ship::moveRight(bool enable)
{
    itsRight = enable;
}

/**
 * @brief Set the flag for moving left.
 *
 * @param enable Boolean flag to enable or disable moving left.
 */
void Ship::moveLeft(bool enable)
{
    itsLeft = enable;
}

/**
 * @brief Get the bounding rectangle of the avatar.
 *
 * @return QRect The bounding rectangle of the avatar.
 */
QRect Ship::getRect()
{
    return itsShip;
}

void Ship::setItsShield(int shield)
{
    itsShield = shield;
}

int Ship::getItsShield()
{
    return itsShield;
}

void Ship::setItsCannon(int cannon)
{
    itsCannon = cannon;
}

int Ship::getItsCannon() const
{
    return itsCannon;
}
