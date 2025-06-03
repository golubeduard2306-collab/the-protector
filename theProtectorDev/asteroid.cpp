#include "asteroid.h"
#include <QDebug> // Optionnel, pour les messages de débogage

// Définition du constructeur corrigée
asteroid::asteroid(float initialX, float initialY, int size, int speedX, int speedY, int hp,
                   QGraphicsItem *parentGraphics, QObject *parentObject)
    : QObject(parentObject),
    QGraphicsEllipseItem(parentGraphics)
{
    this->pv = hp;
    this->xSpeed = speedX;
    this->ySpeed = speedY;

    // Définir la forme et la taille de l'ellipse (l'astéroïde lui-même)

    setRect(-size / 2.0, -size / 2.0, size, size);

    initialX = 450;
    initialY = 250;
    setPos(initialX, initialY);

    // Définir l'apparence de l'astéroïde
    QBrush brush;
    brush.setStyle(Qt::SolidPattern);
    brush.setColor(Qt::gray); // Couleur grise
    setBrush(brush);


    // Création et configuration du timer pour le mouvement
    // Le timer est créé avec 'this' comme parent, donc il sera détruit automatiquement
    // lorsque l'objet 'asteroid' sera détruit.
    QTimer *moveTimer = new QTimer(this);
    connect(moveTimer, &QTimer::timeout, this, &asteroid::moveAsteroid);
    moveTimer->start(30); // Déclenche le slot moveAsteroid() toutes les 30 millisecondes
}


// Implémentation du slot pour faire bouger l'astéroïde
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
    this->pv -= damage;
    qDebug() << "Astéroïde touché ! PV restants :" << this->pv;

    // if (this->pv <= 0) {
    //     destroyAsteroid();
    // }
}
