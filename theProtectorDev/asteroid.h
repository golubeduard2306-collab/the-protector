// asteroid.h
#ifndef ASTEROID_H
#define ASTEROID_H

#include "typeDef.h"
#include <QObject>
#include <QRectF>              // Pour la forme de l'astéroïde
#include <QTimer>              // Pour le mouvement
#include <QBrush>              // Pour la couleur
#include <QGraphicsScene>
#include <QGraphicsTextItem>
#include "machinegun.h"

#include <cmath> // pour sqrt()
#include <random>

// taille des niveaux

const int GroundLvl = 520;
const int HeightLvl = 10;
const int WeightLvl = 960;

class asteroid
{

private:
    AsteroidSize itsSize;
    QRectF itsAsteroid;
    int health;
    int xSpeed;
    int ySpeed;
    int size;
    int level;
    int itsDirection;


    qreal angle;
    qreal rotationSpeed;

    QPointF position;
    QPointF velocity;
    QRectF itsRect;
    float bounceFactor = 0.9;
    float mass;


    const float gravity = 1;
    float reboundHeight = 350;

    QGraphicsTextItem* pvTextItem = nullptr;


public:
    // Constructeur corrigé et complété :
    // - initialX, initialY : position de départ
    // - size : taille de l'astéroïde
    // - speedX, speedY : vitesse de déplacement
    asteroid(AsteroidSize size, QPointF position, int direction = +1, bool randomSpawn = false);
    bool isDestroyed() const;
    void destroyAsteroid();
    void takeDamage(int damage);
    void updateAsteroid();


    QRectF getQRectF();
    AsteroidSize getSize() const { return itsSize; }
    int getHealth() const;
    qreal getAngle() const;



};

#endif // ASTEROID_H
