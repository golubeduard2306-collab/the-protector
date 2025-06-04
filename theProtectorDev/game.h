#ifndef GAME_H
#define GAME_H

#include <QObject>
#include <QTimer>
#include <vector>
#include "ship.h"
#include "asteroid.h"
#include "titanboss.h"


class Game : public QObject
{
    Q_OBJECT
private:
    Ship *itsShip;
    TitanBoss *itsTitanBoss;
    QTimer* itsShipTimer;
    QTimer* itsAsteroidTimer;
    int itsLevelWidth;
    int itsLevelBottom;
    int itsLevel;
    std::vector<asteroid *> itsAsteroidVector;

public:
    Game(int LevelWidth, int LevelBottom, int level, QObject *parent = nullptr);
    Ship *getItsShip();
    TitanBoss *getItsTitanBoss();
    void moveLeft(bool itsAction);
    void moveRight(bool itsAction);
    std::vector<asteroid *> *getItsAsteroids() const;
    void setupLevel(int level);


private slots:
    void gameloopShip();
    void gameloopAsteroid();
};

#endif // GAME_H
