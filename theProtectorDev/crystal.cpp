// Fichier : crystal.cpp
#include "crystal.h"
#include <random>

// On peut définir les constantes ici
const int CRYSTAL_SIZE = 25;
const int GROUND_LEVEL_CRYSTAL = 520; // Renommé pour éviter les conflits

// Implémentation du constructeur
Crystal::Crystal(QPointF position, CrystalType type)
    : itsType(type), ySpeed(0.0), gravity(1.5) // On initialise les membres ici
{
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<> dis(-3, 3);
    qreal xSpeed = dis(gen);

    itsRect = QRectF(position, QSizeF(CRYSTAL_SIZE, CRYSTAL_SIZE));
    itsRect.moveLeft(itsRect.left() + xSpeed);
}

// Implémentation de la fonction updateCrystal
void Crystal::updateCrystal()
{
    if (itsRect.bottom() < GROUND_LEVEL_CRYSTAL) {
        ySpeed += gravity;
        itsRect.moveTop(itsRect.top() + ySpeed);

        if (itsRect.bottom() > GROUND_LEVEL_CRYSTAL) {
            itsRect.moveBottom(GROUND_LEVEL_CRYSTAL);
        }
    }
}

// Implémentation des getters
QRectF Crystal::getRect() const {
    return itsRect;
}

CrystalType Crystal::getType() const {
    return itsType;
}
