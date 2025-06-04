#ifndef GAME_H
#define GAME_H

#include <QObject>
#include <QTimer>
#include <vector>
#include "ship.h"
#include "asteroid.h"


class Game : public QObject
{
    Q_OBJECT
private:
    Ship *itsShip;
    QTimer* itsShipTimer;
    QTimer* itsAsteroidTimer;
    int itsLevelWidth;
    int itsLevelBottom;
    std::vector<asteroid *> itsAsteroidVector;

public:
    Game(int LevelWidth, int LevelBottom, QObject *parent = nullptr);
    Ship *getItsShip();
    asteroid *getItsAsteroid();
    void moveLeft(bool itsAction);
    void moveRight(bool itsAction);
    std::vector<asteroid *> *getItsAsteroids() const;


private slots:
    void gameloopShip();
    void gameloopAsteroid();
};

#endif // GAME_H
