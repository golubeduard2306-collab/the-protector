#ifndef MACHINEGUN_H
#define MACHINEGUN_H
#include <ship.h>
#include "bullet.h"

class MachineGun
{
private:
    int itsShootSpeed;
    int itsDamage;
    int itsCanon;

    std::vector<bullet*> itsBullets;  // Liste de balles tirées
    Ship* itsShip;  // Référence au vaisseau pour connaître sa position

public:
    MachineGun(int shootSpeed, int damage, int canon, Ship* ship);
    ~MachineGun();
    void shoot();
    const std::vector<bullet*>& getBullets() const;
    QRect getItsGun() const;
};

#endif // MACHINEGUN_H
