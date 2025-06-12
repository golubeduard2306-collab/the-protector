#ifndef MACHINEGUN_H
#define MACHINEGUN_H

#include <vector>
#include "bullet.h"
#include "ship.h"
#include <QRect>

class MachineGun
{
private:
    int itsShootSpeed;
    int itsDamage = 2;
    int itsCanon = 0;
    int itsNumberCannon = 0;
    Ship* itsShip;
    std::vector<bullet*> itsBullets;

public:
    MachineGun(int shootSpeed, int damage, int canon, Ship* ship);
    ~MachineGun();

    void shoot();
    void updateBullets();
    const std::vector<bullet*>& getBullets() const; // pour ne pas modifer les asteroides (les lire par exemple)
    std::vector<bullet*>& getBullets(); // pour modifier les asteroides

    QRect getItsGun() const;
    int getItsDamage();

    void setItsNumberCannon(int numberCannon);
    int getItsNumberCannon();

};

#endif // MACHINEGUN_H
