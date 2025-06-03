#ifndef GAME_H
#define GAME_H

#include <QObject>
#include <QTimer>
#include "ship.h"

class Game : public QObject
{
    Q_OBJECT
private:
    Ship *itsShip;
    QTimer* itsTimer;

public:
    Game(QObject *parent = nullptr);
    Ship *getItsShip();

private slots:
    void gameloop();
};

#endif // GAME_H
