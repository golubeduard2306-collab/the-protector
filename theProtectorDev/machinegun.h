#ifndef MACHINEGUN_H
#define MACHINEGUN_H
#include <ship.h>
#include <bullet.h>

class MachineGun
{
private:
    int itsShootSpeed;
    int itsDamage;
    int itsCanon;
public:
    MachineGun(int shootSpeed, int damage, int canon);
    void shoot();
};

#endif // MACHINEGUN_H
