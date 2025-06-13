#ifndef Sniper_H
#define Sniper_H

#include <vector>
#include "bullet.h"
#include "ship.h"
#include <QRect>
#include "weapon.h"


class Sniper : public Weapon
{
private:
    int itsShootSpeed;
    int itsDamage = 2;
    int itsCanon;
    int itsNumberCannon;
    Ship* itsShip;
    std::vector<bullet*> itsBullets;

public:
    Sniper(int canon, Ship* ship);
    ~Sniper();

    void shoot();
    void updateBullets();
    const std::vector<bullet*>& getBullets() const; // pour ne pas modifer les asteroides (les lire par exemple)
    std::vector<bullet*>& getBullets(); // pour modifier les asteroides

    QRect getItsGun() const;
    int getItsDamage() const override;
    int getShootSpeed() const override;

    void setItsNumberCannon(int numberCannon);
    int getItsNumberCannon();

};

#endif // Sniper_H
