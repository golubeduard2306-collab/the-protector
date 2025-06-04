// asteroid.h
#ifndef ASTEROID_H
#define ASTEROID_H

#include <QObject>
#include <QRectF>              // Pour la forme de l'astéroïde
#include <QTimer>              // Pour le mouvement
#include <QBrush>              // Pour la couleur
#include <QGraphicsScene>
#include <cmath> // pour sqrt()// Pour pouvoir se retirer de la scène

// taille des niveaux

const int GroundLvl = 540;
const int HeightLvl = 0;
const int WeightLvl = 960;

class asteroid
{

private:
    QRectF itsAsteroid;
    int pv;
    int xSpeed;
    int ySpeed;
    int size;
    int level;
    QPointF position;
    QPointF velocity;
    float bounceFactor = 0.9;
    float mass;

    const float gravity = 1;
    float reboundHeight = 350;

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
