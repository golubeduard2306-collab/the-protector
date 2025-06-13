#include "sniper.h"


Sniper::Sniper(int canon, Ship* ship)
    : itsNumberCannon(canon), itsShip(ship)
{
    // On définit ici les stats de base du sniper
    itsShootSpeed = 800; // Cadence lente
    itsDamage = 40;      // Dégâts élevés
}

Sniper::~Sniper()
{
    for (bullet* a : itsBullets) {
        delete a;
    }
    // delete itsShip;
}

void Sniper::shoot()
{
    // On récupère la position du vaisseau
    if (itsNumberCannon == 0)
    {
        QRect shipRect = itsShip->getRect();
        int bulletX = shipRect.x() + shipRect.width() / 2;  // Milieu du vaisseau
        int bulletY = shipRect.y();

        bullet* newBullet = new bullet(bulletX, bulletY);
        newBullet->setDamage(getItsDamage());
        itsBullets.push_back(newBullet);
    }
    else if (itsNumberCannon == 1)
    {
        QRect shipRect = itsShip->getRect();
        int bulletX = shipRect.x() + shipRect.width();
        int bulletY = shipRect.y();
        int bulletX2 = shipRect.x();
        int bulletY2 = shipRect.y();
        bullet* newBullet = new bullet(bulletX, bulletY);
        newBullet->setDamage(getItsDamage());
        itsBullets.push_back(newBullet);
        bullet* newBullet2 = new bullet(bulletX2, bulletY2);
        newBullet->setDamage(getItsDamage());
        itsBullets.push_back(newBullet2);
    }
    else if (itsNumberCannon == 2)
    {
        QRect shipRect = itsShip->getRect();
        int bulletX = shipRect.x() + shipRect.width();
        int bulletY = shipRect.y();
        int bulletX2 = shipRect.x();
        int bulletY2 = shipRect.y();
        int bulletX3 = shipRect.x() + shipRect.width() / 2;  // Milieu du vaisseau
        int bulletY3 = shipRect.y();
        bullet* newBullet = new bullet(bulletX, bulletY);
        newBullet->setDamage(getItsDamage());
        itsBullets.push_back(newBullet);
        bullet* newBullet2 = new bullet(bulletX2, bulletY2);
        newBullet->setDamage(getItsDamage());
        itsBullets.push_back(newBullet2);
        bullet* newBullet3 = new bullet(bulletX3, bulletY3);
        newBullet->setDamage(getItsDamage());
        itsBullets.push_back(newBullet3);
    }
}

QRect Sniper::getItsGun() const
{
    return QRect(itsShip->getRect().x() + itsCanon, itsShip->getRect().y(), 2, 4);
}

void Sniper::updateBullets()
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

int Sniper::getShootSpeed() const
{
    return itsShootSpeed;
}

int Sniper::getItsDamage() const
{
    return itsDamage;
}

std::vector<bullet*>& Sniper::getBullets()
{
    return itsBullets;
}

void Sniper::setItsNumberCannon(int numberCannon)
{
    itsNumberCannon = numberCannon;
}

int Sniper::getItsNumberCannon()
{
    return itsNumberCannon;
}

const std::vector<bullet*>& Sniper::getBullets() const
{
    return itsBullets;
}
