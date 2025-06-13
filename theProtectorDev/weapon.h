#ifndef WEAPON_H
#define WEAPON_H

#include <vector>
#include "bullet.h"

class Weapon
{
public:
    Weapon();
    virtual ~Weapon() {}

    virtual void shoot() = 0;
    virtual void updateBullets() = 0;

    virtual const std::vector<bullet*>& getBullets() const = 0;
    virtual std::vector<bullet*>& getBullets() = 0;

    virtual int getItsDamage() const = 0;
    virtual int getShootSpeed() const = 0;

};

#endif // WEAPON_H
