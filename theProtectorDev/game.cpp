#include "game.h"

Game::Game(int LevelWidth, int LevelBottom, QObject *parent)
    : QObject{parent}, itsLevelWidth(LevelWidth), itsLevelBottom(LevelBottom)
{
    itsShip = new Ship(itsLevelWidth/2, itsLevelBottom - 30, 40, 20, itsLevelWidth);
<<<<<<< HEAD
    itsAsteroid = new asteroid(460, -120, 100, 15, 15, 3);
=======
>>>>>>> DEV
    // Set up the game loop timer
    itsShipTimer = new QTimer(this);
    itsAsteroidTimer = new QTimer(this);
    connect(itsShipTimer, SIGNAL(timeout()), this, SLOT(gameloopShip()));
    connect(itsAsteroidTimer, SIGNAL(timeout()), this, SLOT(gameloopAsteroid()));
    itsAsteroidTimer->start(20);

    itsAsteroidVector.resize(5);;

    for(size_t i = 0; i < itsAsteroidVector.size(); i++)
    {
        itsAsteroidVector[i] = new asteroid(MEDIUM, 10);
    }

}

Ship* Game::getItsShip()
{
    return itsShip;
}

std::vector<asteroid *> *Game::getItsAsteroids() const {
    return const_cast<std::vector<asteroid *>*>(&itsAsteroidVector);
}



void Game::moveLeft(bool itsAction)
{
    if(itsAction)
    {
        itsShipTimer->start(3); // Start the game loop with a 3 ms interval
    }
    else
    {
        itsShipTimer->stop();
    }
    itsShip->moveLeft(itsAction);
}

void Game::moveRight(bool itsAction)
{
    if(itsAction)
    {
        itsShipTimer->start(3); // Start the game loop with a 3 ms interval
    }
    else
    {
        itsShipTimer->stop();
    }
    itsShip->moveRight(itsAction);
}

void Game::gameloopShip()
{
    itsShip->updatePosition();
}

void Game::gameloopAsteroid()
{
    for (asteroid* ast : itsAsteroidVector)
    {
        ast->updateAsteroid();
    }
}
