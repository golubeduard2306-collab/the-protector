#include "asteroid.h"
#include <QDebug> // Optionnel, pour les messages de débogage

// Définition du constructeur corrigée
asteroid::asteroid(float initialX, float initialY, int size, int speedX, int speedY, int hp)
    : itsAsteroid(initialX, initialY, size, size), pv(hp), xSpeed(speedX), ySpeed(speedY)
{

    // Définir la forme et la taille de l'ellipse (l'astéroïde lui-même)

    setRect(-size / 2.0, -size / 2.0, size, size);
}


void asteroid::moveAsteroid()
{
    setPos(x() + xSpeed, y() + ySpeed);
    if(x() == 0 || x() == 960)
    {
        xSpeed = -xSpeed;
        ySpeed = -ySpeed;
    }
}



void asteroid::takeDamage(int damage)
{
    pv -= damage;
    qDebug() << "Astéroïde touché ! PV restants :" << this->pv;

    // if (this->pv <= 0) {
    //     destroyAsteroid();
    // }
}

QGraphicsEllipseItem* asteroid::getEllipse()
{
    return &itsAsteroid;
}
