#include "machinegun.h"


MachineGun::MachineGun(int shootSpeed, int damage, int canon, Ship* ship)
    : itsShootSpeed(shootSpeed), itsDamage(damage), itsCanon(canon), itsShip(ship)
{

}

MachineGun::~MachineGun()
{
    for (bullet* a : itsBullets) {
        delete a;
    }
    // delete itsShip;
}

void MachineGun::shoot()
{
    // On récupère la position du vaisseau
    QRect shipRect = itsShip->getRect();
    int bulletX = shipRect.x() + shipRect.width() / 2;  // Milieu du vaisseau
    int bulletY = shipRect.y();

    bullet* newBullet = new bullet(bulletX, bulletY);
    itsBullets.push_back(newBullet);
}



QRect MachineGun::getItsGun() const
{
    return QRect(itsShip->getRect().x() + itsCanon, itsShip->getRect().y(), 2, 4);
}

void MachineGun::updateBullets()
{
    for (bullet* b : itsBullets)
    {
        if (b && b->isActive()) {
            b->updateBullet();

            // Supprime si hors écran (optionnel)
            if (b->getRect().y() < 0) {
                b->setActive(false);
            }
        }
    }
}


int MachineGun::getItsDamage()
{
    return itsDamage;
}


std::vector<bullet*>& MachineGun::getBullets()
{
    return itsBullets;
}
