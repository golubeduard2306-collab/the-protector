#include "game.h"

Game::Game(int LevelWidth, int LevelBottom, int level, QObject *parent)
    : QObject{parent}, itsLevelWidth(LevelWidth), itsLevelBottom(LevelBottom), itsLevel(level)
{
    itsShip = new Ship(itsLevelWidth/2, itsLevelBottom - 30, 40, 20, itsLevelWidth);
    itsGun = new MachineGun(5, 1, 0, itsShip);
    // Set up the game loop timer
    itsShipTimer = new QTimer(this);
    itsAsteroidTimer = new QTimer(this);
    itsShootTimer = new QTimer(this);
    itsPhaseBossTimer = new QTimer(this);
    itsBossTimer = new QTimer(this);
    connect(itsShipTimer, SIGNAL(timeout()), this, SLOT(gameloopShip()));
    connect(itsAsteroidTimer, SIGNAL(timeout()), this, SLOT(gameloopAsteroid()));
    connect(itsShootTimer, &QTimer::timeout, this, [this]() {itsGun->shoot();});
    connect(itsBossTimer, &QTimer::timeout, this, [this]() {itsTitanBoss->updateBossPos(itsShip, itsPhaseBossTimer, itsBossTimer);});
    connect(itsPhaseBossTimer, SIGNAL(timeout()), this, SLOT(gameloopTitanBoss()));
    itsAsteroidTimer->start(20);
    setupLevel(level);

    itsBulletTimer = new QTimer(this);
    connect(itsBulletTimer, &QTimer::timeout, this, &Game::gameloopBullet);
    itsBulletTimer->start(10);
}

Ship* Game::getItsShip()
{
    return itsShip;
}

MachineGun* Game::getItsGun()
{
    return itsGun;
}

const std::vector<asteroid *>& Game::getItsAsteroids() const {
    return itsAsteroidVector;
}
TitanBoss* Game::getItsTitanBoss()
{
    return itsTitanBoss;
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

void Game::startShooting() {
    itsShootTimer->start(80);  // une balle toutes les 200ms
}

void Game::stopShooting() {
    itsShootTimer->stop();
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

void Game::gameloopBullet()
{
    if (!itsGun)
        return;  // évite le crash

    for (bullet* b : itsGun->getBullets())
    {
        if (b)
            b->updateBullet();
    }
}

void Game::gameloopTitanBoss()
{
    itsPhaseBossTimer->stop();
    itsBossTimer->setInterval(1);
    itsTitanBoss->setIsSeek(false);
}

void Game::setupLevel(int level)
{
    itsAsteroidVector.clear();
    switch (level) {
    case 1:
        itsAsteroidVector.resize(5);
        itsAsteroidVector[0] = new asteroid(MEDIUM, 20);
        itsAsteroidVector[1] = new asteroid(MEDIUM, 50);
        itsAsteroidVector[2] = new asteroid(SMALL, 10);
        itsAsteroidVector[3] = new asteroid(SMALL, 20);
        itsAsteroidVector[4] = new asteroid(LARGE, 10);
        break;
    case 2:
        itsAsteroidVector.resize(5);
        itsAsteroidVector[0] = new asteroid(LARGE, 100);
        itsAsteroidVector[1] = new asteroid(MEDIUM, 50);
        itsAsteroidVector[2] = new asteroid(MEDIUM, 50);
        itsAsteroidVector[3] = new asteroid(SMALL, 20);
        itsAsteroidVector[4] = new asteroid(LARGE, 10);
        break;
    case 3:
        itsAsteroidVector.resize(5);
        itsAsteroidVector[0] = new asteroid(SMALL, 7);
        itsAsteroidVector[1] = new asteroid(LARGE, 70);
        itsAsteroidVector[2] = new asteroid(LARGE, 50);
        itsAsteroidVector[3] = new asteroid(LARGE, 60);
        itsAsteroidVector[4] = new asteroid(MEDIUM, 5);
        break;
    case 4:
        itsAsteroidVector.resize(5);
        itsAsteroidVector[0] = new asteroid(MEDIUM, 20);
        itsAsteroidVector[1] = new asteroid(MEDIUM, 50);
        itsAsteroidVector[2] = new asteroid(MEDIUM, 70);
        itsAsteroidVector[3] = new asteroid(MEDIUM, 100);
        itsAsteroidVector[4] = new asteroid(MEDIUM, 150);
        break;
    case 5:
        itsTitanBoss = new TitanBoss();
        itsBossTimer->start(10);
        break;
    default:
        break;
    }
}






















