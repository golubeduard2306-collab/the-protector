// asteroid.h
#ifndef ASTEROID_H
#define ASTEROID_H

#include <QObject>
#include <QRectF>              // Pour la forme de l'astéroïde
#include <QTimer>              // Pour le mouvement
#include <QBrush>              // Pour la couleur
#include <QGraphicsScene>      // Pour pouvoir se retirer de la scène


class asteroid
{

private:
    QRectF itsAsteroid;
    int pv;
    int xSpeed;
    int ySpeed;
    QPointF position;
    QPointF velocity;

    const float gravity = 9.8; // 9.8 gravité terrestre
    const float reboundHeight = 500;

public:
    // Constructeur corrigé et complété :
    // - initialX, initialY : position de départ
    // - size : taille de l'astéroïde
    // - speedX, speedY : vitesse de déplacement
    // - hp : points de vie
    asteroid(float initialX, float initialY, int size, int speedX, int speedY, int hp);

    void destroyAsteroid();
    void takeDamage(int damage);
    void updateAsteroid();
    QRectF getQRectF();



};

#endif // ASTEROID_H
