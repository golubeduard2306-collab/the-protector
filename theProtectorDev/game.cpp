#include "game.h"

Game::Game(int LevelWidth, int LevelBottom, QObject *parent)
    : QObject{parent}, itsLevelWidth(LevelWidth), itsLevelBottom(LevelBottom)
{
    itsShip = new Ship(itsLevelWidth/2, itsLevelBottom - 30, 40, 20, itsLevelWidth);
    itsAsteroid = new asteroid(460, 120, 100, 15, 15, 3);
    // Set up the game loop timer
    itsShipTimer = new QTimer(this);
    connect(itsShipTimer, SIGNAL(timeout()), this, SLOT(gameloop()));
    itsShipTimer->start(1); // Start the game loop with a 10 ms interval

}

Ship* Game::getItsShip()
{
    return itsShip;
}


asteroid* Game::getItsAsteroid()
{
    return itsAsteroid;
}

void Game::setItsMoveLeft(bool aValue)
{
    itsMoveLeft = aValue;
}

void Game::setItsMoveRight(bool aValue)
{
    itsMoveRight = aValue;
}

void Game::gameloop()
{
    qDebug("itsUpdate");
    itsShip->updatePosition();
    itsAsteroid->updateAsteroid();
}
