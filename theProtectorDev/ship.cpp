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
