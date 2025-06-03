#include "game.h"

Game::Game(int LevelWidth, int LevelBottom, QObject *parent)
    : QObject{parent}, itsLevelWidth(LevelWidth), itsLevelBottom(LevelBottom)
{
    itsShip = new Ship(itsLevelWidth/2, itsLevelBottom - 30, 40, 20, itsLevelWidth);
    itsAsteroid = new asteroid(460, 270, 100, 15, 15, 3);
    // Set up the game loop timer
    itsTimer = new QTimer(this);
    connect(itsTimer, SIGNAL(timeout()), this, SLOT(gameloop()));
    itsTimer->start(17); // Start the game loop with a 10 ms interval


}

Ship* Game::getItsShip()
{
    return itsShip;
}


asteroid* Game::getItsAsteroid()
{
    return itsAsteroid;
}

void Game::gameloop()
{
    itsShip->updatePosition();
    itsAsteroid->updateAsteroid();
}
