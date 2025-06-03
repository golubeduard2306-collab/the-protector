#include "game.h"

Game::Game(QObject *parent)
    : QObject{parent}
{
    itsShip = new Ship(480, 510, 40, 20);
    // Set up the game loop timer
    itsTimer = new QTimer(this);
    connect(itsTimer, SIGNAL(timeout()), this, SLOT(gameLoop()));
    itsTimer->start(10); // Start the game loop with a 10 ms interval
}

Ship* Game::getItsShip()
{
    return itsShip;
}

void Game::gameloop()
{
    itsShip->updatePosition();
}
