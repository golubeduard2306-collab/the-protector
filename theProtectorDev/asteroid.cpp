#include "asteroid.h"
#include <QDebug>


asteroid::asteroid(AsteroidSize size, int hp) : pv(hp)
{
    // valeur aleatoire pour l'apparition des asteroide et leurs vitesse X

    if(size == LARGE) {
        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_int_distribution<> disY(-110, -100);

        int spawnYAleatoire = disY(gen);

        int initialY = spawnYAleatoire;

        std::uniform_int_distribution<> disX(300, 660);

        int spawnXAleatoire = disX(gen);

        int initialX = spawnXAleatoire;


        std::uniform_int_distribution<> disXSpeed(5, 10);

        int speedXAleatoire = disXSpeed(gen);
        xSpeed = speedXAleatoire;
        itsAsteroid = QRectF(initialX, initialY, size, size);
    }

    if(size == MEDIUM) {
        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_int_distribution<> disY(-110, -100);

        int spawnYAleatoire = disY(gen);

        int initialY = spawnYAleatoire;

        std::uniform_int_distribution<> disX(300, 660);

        int spawnXAleatoire = disX(gen);

        int initialX = spawnXAleatoire;


        std::uniform_int_distribution<> disXSpeed(8, 12);

        int speedXAleatoire = disXSpeed(gen);
        xSpeed = speedXAleatoire;
        itsAsteroid = QRectF(initialX, initialY, size, size);
    }

    if(size == SMALL) {
        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_int_distribution<> disY(-110, -100);

        int spawnYAleatoire = disY(gen);

        int initialY = spawnYAleatoire;

        std::uniform_int_distribution<> disX(300, 660);

        int spawnXAleatoire = disX(gen);

        int initialX = spawnXAleatoire;


        std::uniform_int_distribution<> disXSpeed(8, 15);

        int speedXAleatoire = disXSpeed(gen);
        xSpeed = speedXAleatoire;
        itsAsteroid = QRectF(initialX, initialY, size, size);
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
    // if (itsAsteroid.top() <= HeightLvl) {
    //     itsAsteroid.moveTop(HeightLvl);
    //     ySpeed = abs(ySpeed) * bounceFactor;  // Rebond vers le bas
    // }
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
