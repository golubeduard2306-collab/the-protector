#include "game.h"

Game::Game(int LevelWidth, int LevelBottom, int level, double speed, int fireRate, QObject *parent)
    : QObject{parent}, itsLevelWidth(LevelWidth), itsLevelBottom(LevelBottom), itsLevel(level), itsMoveSpeed(speed), itsFireRate(fireRate)
{
    itsShip = new Ship(itsLevelWidth/2, itsLevelBottom - 80, 80, 80, itsLevelWidth);
    itsGun = new MachineGun(5, 5, 0, itsShip);
    // Set up the game loop timer
    itsShipTimer = new QTimer(this);
    itsAsteroidTimer = new QTimer(this);
    itsShootTimer = new QTimer(this);
    itsPhaseBossTimer = new QTimer(this);
    itsBossTimer = new QTimer(this);
    itsLevelUpTimer = new QTimer(this);
    connect(itsShipTimer, SIGNAL(timeout()), this, SLOT(gameloopShip()));
    connect(itsAsteroidTimer, SIGNAL(timeout()), this, SLOT(gameloopAsteroid()));
    connect(itsShootTimer, &QTimer::timeout, this, [this]() {itsGun->shoot();});
    connect(itsBossTimer, &QTimer::timeout, this, [this]() {itsTitanBoss->updateBossPos(itsShip, itsPhaseBossTimer, itsBossTimer);});
    connect(itsPhaseBossTimer, SIGNAL(timeout()), this, SLOT(gameloopTitanBoss()));
    connect(itsLevelUpTimer, &QTimer::timeout, this, [this]() {itsLevel++;setupLevel(itsLevel);itsLevelUpTimer->stop();});
    itsAsteroidTimer->start(20);
    setupLevel(itsLevel);

    itsBulletTimer = new QTimer(this);
    connect(itsBulletTimer, &QTimer::timeout, this, &Game::gameloopBullet);
    itsBulletTimer->start(10);

}

Game::~Game()
{
    for (auto* underList : itsAsteroidVector) {
        for (asteroid* ast : *underList) {
            delete ast;
        }
        delete underList;
    }
    delete itsBulletTimer;
    delete itsShipTimer;
    delete itsAsteroidTimer;
    delete itsShootTimer;
    delete itsPhaseBossTimer;
    delete itsBossTimer;
    delete itsLevelUpTimer;
    delete itsShip;
    delete itsGun;
}

Ship* Game::getItsShip()
{
    return itsShip;
}

MachineGun* Game::getItsGun()
{
    return itsGun;
}

const std::list<std::list<asteroid *>*>& Game::getItsAsteroids() const {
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
        itsShipTimer->start(itsMoveSpeed); // gestion du mouvement a gauche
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
        itsShipTimer->start(itsMoveSpeed); // gestion du mouvement a droite
    }
    else
    {
        itsShipTimer->stop();
    }
    itsShip->moveRight(itsAction);
}

void Game::startShooting() {
    itsShootTimer->start(itsFireRate);  // fire rate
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
    if(itsAsteroidVector.empty() && itsLevel < 5)
    {
        qDebug("Asteroid is empty");
        itsLevel++;
        setupLevel(itsLevel);
        emit signalNewLevel();
    }
    else if (itsAsteroidVector.front()->empty())
    {
        itsAsteroidVector.pop_front();
        if(itsAsteroidVector.empty())
        {
            isCheckColision = false;
        }
    }
    else
    {
        for (asteroid* ast : *itsAsteroidVector.front())
        {
            ast->updateAsteroid();
        }
    }
}

int Game::getItsLvl()
{
    return itsLevel;
void Game::gameloopBullet() {
    itsGun->updateBullets();
    if(isCheckColision)
    {
        checkCollision();
    }
}

void Game::gameloopBullet()
{
    if (!itsGun) return;

    auto& bullets = const_cast<std::vector<bullet*>&>(itsGun->getBullets());
    std::vector<asteroid*> newAsteroids;  // pour stocker les fragments à ajouter après la boucle

    for (size_t i = 0; i < bullets.size(); ++i)
    {
        bullet* b = bullets[i];
        if (!b) continue;
        b->updateBullet();
        QRect bulletRect = b->getRect();

        for (size_t j = 0; j < itsAsteroidVector.size(); ++j)
        {
            asteroid* ast = itsAsteroidVector[j];
            if (ast->getQRectF().toRect().intersects(bulletRect))
            {
                emit signalAsteroidDestroyed();

                // === Préparer les fragments ===
                QPointF pos = ast->getQRectF().center();

                if (ast->getSize() == LARGE) {
                    newAsteroids.push_back(new asteroid(MEDIUM, pos + QPointF(-10, 0), -1, false));
                    newAsteroids.push_back(new asteroid(MEDIUM, pos + QPointF(10, 0), 1, false));
                } else if (ast->getSize() == MEDIUM) {
                    newAsteroids.push_back(new asteroid(SMALL, pos + QPointF(-5, 0), -1, false));
                    newAsteroids.push_back(new asteroid(SMALL, pos + QPointF(5, 0), 1, false));
                }

                delete b;
                bullets.erase(bullets.begin() + i);
                --i;

                delete ast;
                itsAsteroidVector.erase(itsAsteroidVector.begin() + j);
                --j;

                break; // sortir de la boucle des astéroïdes
            }
        }
    }

    // === Ajout des fragments après la boucle ===
    for (asteroid* newAst : newAsteroids)
    {
        itsAsteroidVector.push_back(newAst);
    }
}


void Game::gameloopTitanBoss()
{
    itsPhaseBossTimer->stop();
    itsBossTimer->setInterval(1);
    itsTitanBoss->setIsSeek(false);

    if (itsTitanBoss->isDefeated()) {
        itsBossTimer->stop();
        emit signalVictory();
        delete itsTitanBoss;
        itsTitanBoss = nullptr;
    }
}



void Game::checkCollision()
{
    if (!itsGun || !itsShip) return;

    auto& bullets = itsGun->getBullets();

    QRect shipRect = itsShip->getRect();
    QRectF bossRect = itsTitanBoss ? itsTitanBoss->getItsTitanBoss() : QRectF();

    // === Collisions : balle vs astéroïdes / boss ===
    for (size_t i = 0; i < bullets.size(); ++i)
    {
        bullet* b = bullets[i];
        // si une balle est supprimé on passe au suivant pour pas crash
        if (b == nullptr) {
            continue;
        }
        b->updateBullet();
        QRect bulletRect = b->getRect();

        if(!itsAsteroidVector.empty())
        {
            // --- Balle vs astéroïdes ---
            for (asteroid* ast : *itsAsteroidVector.front())
            {
                if (ast->getQRectF().toRect().intersects(bulletRect)) {
                    qDebug() << itsGun->getItsDamage();
                    ast->takeDamage(itsGun->getItsDamage());

                    delete b;
                    bullets.erase(bullets.begin() + i);
                    --i;

                    if (ast->isDestroyed()) {
                        emit signalAsteroidDestroyed();

                        QPointF pos = ast->getQRectF().center();

                        emit explosionAt(pos);

                        if (ast->getSize() == LARGE) {
                            itsAsteroidVector.front()->push_back(new asteroid(MEDIUM, pos + QPointF(-10, 0), -1, false));
                            itsAsteroidVector.front()->push_back(new asteroid(MEDIUM, pos + QPointF(10, 0), 1, false));
                        } else if (ast->getSize() == MEDIUM) {
                            itsAsteroidVector.front()->push_back(new asteroid(SMALL, pos + QPointF(-5, 0), -1, false));
                            itsAsteroidVector.front()->push_back(new asteroid(SMALL, pos + QPointF(5, 0), 1, false));
                        }

                        itsAsteroidVector.front()->remove(ast);
                    }
                    break; // on sort de la boucle astéroïdes, car cette balle est détruite
                }
            }
        }

        // --- Balle vs boss ---
        if (itsTitanBoss && bossRect.toRect().intersects(bulletRect) && !itsTitanBoss->getIsClimb())
        {
            itsTitanBoss->takeDamage(1);
            delete b;
            bullets.erase(bullets.begin() + i);
            --i;
        }
    }

    if (!itsAsteroidVector.empty())
    {
        for (asteroid* ast : *itsAsteroidVector.front())
        {
            QRectF rectF = ast->getQRectF();
            if (!std::isnan(rectF.x()) && !std::isnan(rectF.y()) && !std::isnan(rectF.width()) && !std::isnan(rectF.height())) {
                if (rectF.toRect().intersects(shipRect)) {
                    qDebug() << "Vaisseau touché par un astéroïde !";
                    // Ajouter ici gestion dégâts du vaisseau
                    isCheckColision = false;
                    emit signalShipHit();
                    break;
                }
            }
        }
    }

    // === Collision : vaisseau vs boss ===
    if (itsTitanBoss && bossRect.toRect().intersects(shipRect))
    {
        qDebug() << "Vaisseau touché par le boss !";
        // Ajouter ici gestion dégâts ou mort
        emit signalShipHit();
    }
}






void Game::setupLevel(int level)
{
    // Nettoyer les anciens astéroïdes
    for (auto* underList : itsAsteroidVector) {
        for (asteroid* ast : *underList) {
            delete ast;
        }
        delete underList;
    }

    switch (level) {
    case 1:
    {
        qDebug("setup lvl 1");
        std::list<asteroid *>* frstWave = new std::list<asteroid *>;
        std::list<asteroid *>* sndWave = new std::list<asteroid *>;
        std::list<asteroid *>* trdWave = new std::list<asteroid *>;

        frstWave->push_back(new asteroid(SMALL,  QPointF(10, 0), 1));
        frstWave->push_back(new asteroid(MEDIUM,  QPointF(50, 0), 1));


        sndWave->push_back(new asteroid(SMALL,  QPointF(60, 0), 1));
        sndWave->push_back(new asteroid(SMALL,  QPointF(110, 0), -1));
        sndWave->push_back(new asteroid(SMALL,  QPointF(160, 0), 1));

        trdWave->push_back(new asteroid(SMALL,  QPointF(210, 0), -1));
        trdWave->push_back(new asteroid(MEDIUM,  QPointF(260, 0), 1));
        trdWave->push_back(new asteroid(SMALL,  QPointF(310, 0), -1));

        itsAsteroidVector.push_back(frstWave);
        itsAsteroidVector.push_back(sndWave);
        itsAsteroidVector.push_back(trdWave);

        isCheckColision = true;
        break;
    }
    case 2:
    {
        qDebug("setup lvl 2");
        std::list<asteroid *>* frstWave = new std::list<asteroid *>;
        std::list<asteroid *>* sndWave = new std::list<asteroid *>;
        std::list<asteroid *>* trdWave = new std::list<asteroid *>;

        frstWave->push_back(new asteroid(MEDIUM,  QPointF(10, 0), 1));
        frstWave->push_back(new asteroid(MEDIUM,  QPointF(10, 0), 1));

        sndWave->push_back(new asteroid(MEDIUM,  QPointF(60, 0), 1));
        sndWave->push_back(new asteroid(LARGE,  QPointF(110, 0), 1));
        sndWave->push_back(new asteroid(SMALL,  QPointF(160, 0), 1));

        trdWave->push_back(new asteroid(LARGE,  QPointF(210, 0), -1));
        trdWave->push_back(new asteroid(MEDIUM,  QPointF(260, 0), -1));
        trdWave->push_back(new asteroid(MEDIUM,  QPointF(310, 0), -1));

        itsAsteroidVector.push_back(frstWave);
        itsAsteroidVector.push_back(sndWave);
        itsAsteroidVector.push_back(trdWave);

        // randomWave();

        isCheckColision = true;
        break;
    }
    case 3:
    {
        qDebug("setup lvl 3");
        std::list<asteroid *>* frstWave = new std::list<asteroid *>;
        std::list<asteroid *>* sndWave = new std::list<asteroid *>;
        std::list<asteroid *>* trdWave = new std::list<asteroid *>;

        frstWave->push_back(new asteroid(SMALL,  QPointF(10, 0), 1));

        sndWave->push_back(new asteroid(SMALL,  QPointF(60, 0), 1));
        sndWave->push_back(new asteroid(SMALL,  QPointF(110, 0), 1));
        sndWave->push_back(new asteroid(SMALL,  QPointF(160, 0), 1));

        trdWave->push_back(new asteroid(SMALL,  QPointF(210, 0), -1));
        trdWave->push_back(new asteroid(SMALL,  QPointF(260, 0), -1));
        trdWave->push_back(new asteroid(SMALL,  QPointF(310, 0), -1));

        itsAsteroidVector.push_back(frstWave);
        itsAsteroidVector.push_back(sndWave);
        itsAsteroidVector.push_back(trdWave);

        isCheckColision = true;
        break;
    }
    case 4:
    {
        qDebug("setup lvl 4");
        std::list<asteroid *>* frstWave = new std::list<asteroid *>;
        std::list<asteroid *>* sndWave = new std::list<asteroid *>;
        std::list<asteroid *>* trdWave = new std::list<asteroid *>;

        frstWave->push_back(new asteroid(SMALL,  QPointF(10, 0), 1));

        sndWave->push_back(new asteroid(SMALL,  QPointF(60, 0), 1));
        sndWave->push_back(new asteroid(SMALL,  QPointF(110, 0), 1));
        sndWave->push_back(new asteroid(SMALL,  QPointF(160, 0), 1));

        trdWave->push_back(new asteroid(SMALL,  QPointF(210, 0), -1));
        trdWave->push_back(new asteroid(SMALL,  QPointF(260, 0), -1));
        trdWave->push_back(new asteroid(SMALL,  QPointF(310, 0), -1));

        itsAsteroidVector.push_back(frstWave);
        itsAsteroidVector.push_back(sndWave);
        itsAsteroidVector.push_back(trdWave);

        isCheckColision = true;
        break;
    }
    case 5:
    {
        qDebug("setup Boss");
        itsTitanBoss = new TitanBoss();
        itsBossTimer->start(10);
        itsAsteroidTimer->stop();

        isCheckColision = true;
        break;
    }
    default:
    {
        break;
    }
    }
}


void Game::setPaused(bool paused)
{
    if(paused)
    {
        if(itsLevel < 4)
        {
            itsShipTimer->stop();
            itsAsteroidTimer->stop();
            itsBulletTimer->stop();
        }
        else
        {
            itsShipTimer->stop();
            itsPhaseBossTimer->stop();
            itsBossTimer->stop();
            itsBulletTimer->stop();

        }
    }
    else
    {
        if(itsLevel < 4)
        {
            itsShipTimer->start();
            itsAsteroidTimer->start();
            itsBulletTimer->start();
        }
        else
        {
            itsShipTimer->start();
            itsPhaseBossTimer->start();
            itsBossTimer->start();
            itsBulletTimer->start();
        }
    }
}

void Game::randomWave()
{
    std::random_device rd;
    std::mt19937 g(rd());

    std::vector<std::list<asteroid *>*> randomVector(itsAsteroidVector.begin(), itsAsteroidVector.end());

    std::shuffle(randomVector.begin(), randomVector.end(), g);

    for (auto* underList : itsAsteroidVector) {
        for (asteroid* ast : *underList) {
            delete ast;
        }
        delete underList;
    }

    for (auto* list : randomVector)
    {
        itsAsteroidVector.push_back(list);
    }
}













