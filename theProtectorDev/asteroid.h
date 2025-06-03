// asteroid.h
#ifndef ASTEROID_H
#define ASTEROID_H

#include <QObject>
#include <QGraphicsEllipseItem> // Pour la forme de l'astéroïde
#include <QTimer>              // Pour le mouvement
#include <QBrush>              // Pour la couleur
#include <QGraphicsScene>      // Pour pouvoir se retirer de la scène

class asteroid : public QObject, public QGraphicsEllipseItem
{
    Q_OBJECT
public:
    // Constructeur corrigé et complété :
    // - initialX, initialY : position de départ
    // - size : taille de l'astéroïde
    // - speedX, speedY : vitesse de déplacement
    // - hp : points de vie
    // - parentGraphics : parent QGraphicsItem optionnel
    // - parentObject : parent QObject optionnel (pour QTimer principalement)
    asteroid(float initialX, float initialY, int size, int speedX, int speedY, int hp,
             QGraphicsItem *parentGraphics = nullptr, QObject *parentObject = nullptr);

    void destroyAsteroid();
    void takeDamage(int damage);
    int getPv() const; // Ajout d'un accesseur pour les PV

private:
    int pv;
    int xSpeed;
    int ySpeed;

private slots:
    void moveAsteroid();

signals: // Vous pouvez ajouter des signaux plus tard si nécessaire
};

#endif // ASTEROID_H
