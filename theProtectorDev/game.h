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
    QTimer* itsTimer;
    int itsLevelWidth;
    int itsLevelBottom;

public:
    Game(int LevelWidth, int LevelBottom, QObject *parent = nullptr);
    Ship *getItsShip();
    asteroid *getItsAsteroid();

private slots:
    void gameloop();
};

#endif // GAME_H
