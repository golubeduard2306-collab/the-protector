#include "asteroid.h"
#include <QDebug> // Optionnel, pour les messages de débogage

// Définition du constructeur corrigée
asteroid::asteroid(float initialX, float initialY, int size, int speedX, int speedY, int hp)
    : itsAsteroid(initialX, initialY, size, size), pv(hp), xSpeed(speedX), ySpeed(speedY)
{

    switch(level){
    case 1:
        size = 25;
        reboundHeight = 300;

        break;

    case 2:
        size = 50;
        reboundHeight = 350;

        break;

    case 3:
        size = 100;
        reboundHeight = 400;

        break;
    }


}

void asteroid::updateAsteroid() {
    // La gravité s'applique toujours (accélère vers le bas)
    ySpeed += gravity;

    // Déplacer l'astéroïde en X et Y
    itsAsteroid.moveLeft(itsAsteroid.left() + xSpeed);
    itsAsteroid.moveTop(itsAsteroid.top() + ySpeed);

    // Collision avec les murs gauche et droit
    if (itsAsteroid.left() <= 0) {
        itsAsteroid.moveLeft(0);
        xSpeed = -xSpeed;
    }
    else if (itsAsteroid.right() >= WeightLvl) {
        itsAsteroid.moveRight(WeightLvl);
        xSpeed = -xSpeed;
    }

    // Collision avec le sol
    if (itsAsteroid.bottom() >= GroundLvl) {
        itsAsteroid.moveBottom(GroundLvl);

        // Calculer si on peut encore atteindre la hauteur cible
        float vitesseNecessaire = sqrt(2 * gravity * reboundHeight);

        if (abs(ySpeed) > vitesseNecessaire) {
            // Rebond normal avec amortissement
            ySpeed = -ySpeed * bounceFactor;
        } else {
            // Rebond parfait vers la hauteur cible
            ySpeed = -vitesseNecessaire;
        }


    }

    // Collision avec le plafond (optionnel)
    if (itsAsteroid.top() <= HeightLvl) {
        itsAsteroid.moveTop(HeightLvl);
        ySpeed = abs(ySpeed) * bounceFactor;  // Rebond vers le bas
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


QRectF asteroid::getQRectF()
{
    return itsAsteroid;
}
