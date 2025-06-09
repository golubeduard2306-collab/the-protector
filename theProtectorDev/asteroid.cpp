#include "asteroid.h"
#include <QDebug>


asteroid::asteroid(AsteroidSize size, QPointF pos, int direction, bool randomSpawn)
    : itsSize(size), itsDirection(direction) , position(pos)
{
    qDebug() << position;
    QSizeF sizePx;
    switch (size) {
    case SMALL:  sizePx = QSizeF(40, 40); health = 10; break;
    case MEDIUM: sizePx = QSizeF(75, 75); health = 20; break;
    case LARGE:  sizePx = QSizeF(100, 100); health = 35; break;
    }


    if (randomSpawn) {
        // Génère une position aléatoire en haut de l'écran
        std::random_device rd;
        std::mt19937 gen(rd());

        std::uniform_int_distribution<> disY(-110, -100);
        int initialY = disY(gen);

        std::uniform_int_distribution<> disX(300, 660);
        int initialX = disX(gen);

        position = QPointF(initialX, initialY);  // Écrase la position passée
    }

    qDebug() << position;

    itsAsteroid = QRectF(position, sizePx);

    // Vitesse horizontale aléatoire selon la direction
    std::random_device rd;
    std::mt19937 gen(rd());

    std::uniform_int_distribution<> disXSpeed(5, 10);
    int baseSpeed = disXSpeed(gen);
    xSpeed = baseSpeed * itsDirection;

    // Vitesse verticale initiale à 0 (tombe avec la gravité ensuite)
    ySpeed = 0;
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
    health -= damage;
    qDebug() << "Astéroïde touché ! PV restants :" << this->health;

    // if (this->pv <= 0) {
    //     destroyAsteroid();
    // }
}

bool asteroid::isDestroyed() const {
    return health <= 0;
}



QRectF asteroid::getQRectF()
{
    return itsAsteroid;
}

int asteroid::getHealth() const {
    return health;
}
