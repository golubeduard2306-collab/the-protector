#include "asteroid.h"
#include <QDebug>


asteroid::asteroid(AsteroidSize size, QPointF pos, int direction, bool randomSpawn)
    : itsSize(size), itsDirection(direction) , position(pos)
{
    qDebug() << position;
    QSizeF sizePx;
    switch (size) {
    case SMALL:  sizePx = QSizeF(40, 40); health = 10; reboundHeight = 330 ;break;
    case MEDIUM: sizePx = QSizeF(75, 75); health = 20; reboundHeight = 375 ;break;
    case LARGE:  sizePx = QSizeF(100, 100); health = 35; reboundHeight = 450 ;break;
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

    // 1. GESTION DE LA ROTATION
    // Met à jour l'angle à chaque frame en utilisant la vitesse de rotation actuelle
    this->angle += this->rotationSpeed;


    // 2. GESTION DU DÉPLACEMENT
    ySpeed += gravity;

    // Déplace l'astéroïde en utilisant ses vitesses actuelles
    itsAsteroid.moveLeft(itsAsteroid.left() + xSpeed);
    itsAsteroid.moveTop(itsAsteroid.top() + ySpeed);


    // 3. GESTION DES COLLISIONS AVEC LES BORDS DE L'ÉCRAN
    // Collision avec les murs gauche et droit
    if (itsAsteroid.left() <= 0) {
        itsAsteroid.moveLeft(0);
        xSpeed = -xSpeed; // Inverse la vitesse horizontale
    }
    else if (itsAsteroid.right() >= WeightLvl) {
        itsAsteroid.moveRight(WeightLvl);
        xSpeed = -xSpeed; // Inverse la vitesse horizontale
    }

    // Collision avec le sol
    if (itsAsteroid.bottom() >= GroundLvl) {
        itsAsteroid.moveBottom(GroundLvl); // Repositionne l'astéroïde sur le sol

        // declanchement de la rotation lors du rebond
        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_real_distribution<qreal> dis(2.0, 5.0); // Vitesse de rotation aléatoire
        // La rotation est dans le sens du mouvement horizontal
        this->rotationSpeed = dis(gen) * (this->xSpeed > 0 ? 1.0 : -1.0);

        // Calculer si on peut encore atteindre la hauteur cible
        float vitesseNecessaire = sqrt(2 * gravity * reboundHeight);

        if (abs(ySpeed) > vitesseNecessaire) {
            // Rebond normal si la vitesse est suffisante
            ySpeed = -ySpeed * bounceFactor;
        } else {
            // Sinon, on garantit un rebond à une hauteur minimale
            ySpeed = -vitesseNecessaire;
        }
    }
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


qreal asteroid::getAngle() const
{
    return this->angle;
}
