#ifndef SHIP_H
#define SHIP_H

#include <QObject>
#include <QRect>

class Ship
{

private:
    QRect itsShip; ///< The bounding rectangle representing the avatar.
    int itsXSpeed; ///< The horizontal speed of the avatar.
    int itsY = 510; ///< The vertical speed of the avatar.
    bool itsRight = false; ///< Flag indicating whether the avatar is moving right.
    bool itsLeft = false; ///< Flag indicating whether the avatar is moving left.
public:
    Ship(int aX, int aY, int aWidth, int aHeight);

    void updatePosition();

    /**
     * @brief Set the flag for moving right.
     *
     * @param enable Boolean flag to enable or disable moving right.
     */
    void moveRight(bool enable);

    /**
     * @brief Set the flag for moving left.
     *
     * @param enable Boolean flag to enable or disable moving left.
     */
    void moveLeft(bool enable);

    /**
     * @brief Get the bounding rectangle of the avatar.
     *
     * @return QRect The bounding rectangle of the avatar.
     */
    QRect getRect();
};

#endif // SHIP_H
