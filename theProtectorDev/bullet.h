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
    int itsYSpeed = -20;
    bool active = true;
    int itsDamage;


public:
    bullet(int aX, int aY);
    void updateBullet();
    QRect getRect();

    void setDamage(int damage);
    int getDamage() const;

    // Ajout pour gestion de collision :
    void setActive(bool state) { active = state; }
    bool isActive() const { return active; }
};

#endif // BULLET_H
