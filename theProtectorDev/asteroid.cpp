#include "asteroid.h"
#include <QDebug> // Optionnel, pour les messages de débogage

// Définition du constructeur corrigée
asteroid::asteroid(float initialX, float initialY, int size, int speedX, int speedY, int hp)
    : itsAsteroid(initialX, initialY, size, size), pv(hp), xSpeed(speedX), ySpeed(speedY)
{


}


void asteroid::updateAsteroid()
{
    // velocity = std::sqrt(2 * gravity * itsAsteroid.x());
    //double speed = qSqrt(2 * gravity * itsAsteroid.y());
    velocity = QPointF(0, 2);

    QPointF currentTopLeft = itsAsteroid.topLeft();
    QPointF newTopLeft = currentTopLeft + velocity;

    itsAsteroid.moveTo(newTopLeft);
}



void asteroid::takeDamage(int damage)
{
    pv -= damage;
    qDebug() << "Astéroïde touché ! PV restants :" << this->pv;

    // if (this->pv <= 0) {
    //     destroyAsteroid();
    // }
}

QRectF asteroid::getQRectF()
{
    return itsAsteroid;
}
