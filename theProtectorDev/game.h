#ifndef GAME_H
#define GAME_H

#include <QObject>
#include <QTimer>
#include "ship.h"
#include "asteroid.h"


class Game : public QObject
{
    Q_OBJECT
private:
    Ship *itsShip;
    asteroid *itsAsteroid;
    QTimer* itsShipTimer;
    QTimer* itsAsteroidTimer;
    int itsLevelWidth;
    int itsLevelBottom;

public:
    Game(int LevelWidth, int LevelBottom, QObject *parent = nullptr);
    Ship *getItsShip();
    asteroid *getItsAsteroid();
    void moveLeft(bool itsAction);
    void moveRight(bool itsAction);

private slots:
    void gameloopShip();
    void gameloopAsteroid();
};

#endif // GAME_H
