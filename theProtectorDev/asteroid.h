// asteroid.h
#ifndef ASTEROID_H
#define ASTEROID_H

#include <QObject>
#include <QGraphicsEllipseItem> // Pour la forme de l'astéroïde
#include <QTimer>              // Pour le mouvement
#include <QBrush>              // Pour la couleur
#include <QGraphicsScene>      // Pour pouvoir se retirer de la scène

class asteroid : public QGraphicsEllipseItem
{
public:
    // Constructeur corrigé et complété :
    // - initialX, initialY : position de départ
    // - size : taille de l'astéroïde
    // - speedX, speedY : vitesse de déplacement
    // - hp : points de vie
    asteroid(float initialX, float initialY, int size, int speedX, int speedY, int hp);

    QGraphicsEllipseItem itsAsteroid;
    void destroyAsteroid();
    void takeDamage(int damage);
    void moveAsteroid();
    QGraphicsEllipseItem* getEllipse();
    //void updatePosition();

private:
    int pv;
    int xSpeed;
    int ySpeed;

private slots:

signals:
};

#endif // ASTEROID_H
