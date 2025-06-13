#include "game.h"
#include "sniper.h"       // <-- AJOUTEZ CETTE LIGNE
#include "machinegun.h"   // <-- AJOUTEZ CETTE LIGNE
#include <QDebug>

Game::Game(int LevelWidth, int LevelBottom, int level, double speed, int fireRate, int damage, int shield, int cannon, int world, const QString& initialWeaponName, QObject *parent)
    : QObject{parent}, itsLevelWidth(LevelWidth), itsLevelBottom(LevelBottom), itsLevel(level), itsMoveSpeed(speed), itsFireRate(fireRate), itsShield(shield), itsCannon(cannon), itsWorld(world)
{
    itsShip = new Ship(itsLevelWidth/2, itsLevelBottom - 80, 80, 80, itsLevelWidth);
    itsShip->setItsCannon(itsCannon);
    if (initialWeaponName == "Sniper")
    {
        itsWeapon = new Sniper(itsCannon, itsShip);
        qDebug() << "[INFO] Game: Démarrage avec le Sniper.";
    }
    else // Par défaut, ou si c'est "MachineGun"
    {
        itsWeapon = new MachineGun(itsCannon, itsShip);
        qDebug() << "[INFO] Game: Démarrage avec la MachineGun.";
    }
    itsShipTimer = new QTimer(this);
    itsAsteroidTimer = new QTimer(this);
    itsShootTimer = new QTimer(this);
    itsPhaseBossTimer = new QTimer(this);
    itsBossTimer = new QTimer(this);
    itsLevelUpTimer = new QTimer(this);
    itsCrystalTimer = new QTimer(this);
    connect(itsShipTimer, SIGNAL(timeout()), this, SLOT(gameloopShip()));
    connect(itsAsteroidTimer, SIGNAL(timeout()), this, SLOT(gameloopAsteroid()));
    connect(itsShootTimer, &QTimer::timeout, this, [this]() {if (itsWeapon) itsWeapon->shoot();});
    connect(itsBossTimer, &QTimer::timeout, this, [this]() {itsTitanBoss->updateBossPos(itsShip, itsPhaseBossTimer, itsBossTimer);});
    connect(itsPhaseBossTimer, SIGNAL(timeout()), this, SLOT(gameloopTitanBoss()));
    connect(itsLevelUpTimer, &QTimer::timeout, this, [this]() {itsLevel++;setupLevel(itsLevel);itsLevelUpTimer->stop();});
    connect(itsCrystalTimer, &QTimer::timeout, this, &Game::gameloopCrystals);
    itsAsteroidTimer->start(20);
    itsCrystalTimer->start(20);
    setupLevel(itsLevel);
    itsShip->setItsShield(itsShield);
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
    delete itsWeapon;
}

Ship* Game::getItsShip()
{
    return itsShip;
}

Weapon *Game::getItsWeapon()
{
    return itsWeapon;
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

void Game::startShooting()
{
    if (itsWeapon && !itsShootTimer->isActive()) {
        // Affiche la cadence utilisée au moment où le tir commence
        qDebug() << "[DEBUG] Game::startShooting: Démarrage du tir avec une cadence de" << itsWeapon->getShootSpeed() << "ms.";
        itsShootTimer->start(itsWeapon->getShootSpeed());
    }
}

void Game::stopShooting()
{
    itsShootTimer->stop(); //possible crsh ici
}

void Game::gameloopShip()
{
    static bool isLoad = false;
    if(!isLoad)
    {
        isLoad = true;
        itsShip->updatePosition();
        isLoad = false;
    }

}

void Game::gameloopAsteroid()
{
    static bool isLoad = false;
    if(!isLoad)
    {
        isLoad = true;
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
        isLoad = false;
    }
}

int Game::getItsLvl()
{
    return itsLevel;
}
void Game::gameloopBullet() {
    itsWeapon->updateBullets();
    if(isCheckColision)
    {
        checkCollision();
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
        // delete itsTitanBoss;
    }
}

void Game::gameloopCrystals()
{
    for (Crystal* crystal : itsCrystals) {
        crystal->updateCrystal();
    }
}





void Game::checkCollision()
{
    if (!itsWeapon || !itsShip) return;

    auto& bullets = itsWeapon->getBullets();

    QRect shipRect = itsShip->getRect();
    QRectF bossRect = itsTitanBoss ? itsTitanBoss->getItsTitanBoss() : QRectF();

    // === Collisions : balle vs astéroïdes / boss ===
    for (int i = bullets.size() - 1; i >= 0; --i) // Parcours inverse pour éviter les problèmes d'index
    {
        bullet* b = bullets[i];
        // si une balle est supprimé on passe au suivant pour pas crash
        if (b == nullptr) {
            bullets.erase(bullets.begin() + i); // Supprimer les balles nulles
            continue;
        }
        b->updateBullet();
        QRect bulletRect = b->getRect();

        bool bulletDestroyed = false; // Flag pour savoir si la balle a été détruite

        if(!itsAsteroidVector.empty())
        {
            // --- Balle vs astéroïdes ---
            for (asteroid* ast : *itsAsteroidVector.front())
            {
                if (ast && ast->getQRectF().toRect().intersects(bulletRect)) { // Vérifier que ast n'est pas null

                    qDebug() << itsWeapon->getItsDamage();
                    ast->takeDamage(itsWeapon->getItsDamage());

                    delete b;
                    bullets.erase(bullets.begin() + i);
                    bulletDestroyed = true;

                    if (ast->isDestroyed()) {
                        emit signalAsteroidDestroyed();

                        QPointF pos = ast->getQRectF().center();

                        emit explosionAt(pos);

                        int crystalCount = 1;
                        CrystalType type;
                        switch (ast->getSize()) {
                        case LARGE:  type = RED_CRYSTAL;   crystalCount = 5; break; // Le gros lâche 5 cristaux rouges
                        case MEDIUM: type = BLUE_CRYSTAL;  crystalCount = 3; break; // Le moyen 3 bleus
                        case SMALL:  type = GREEN_CRYSTAL; crystalCount = 1; break; // Le petit 1 vert
                        }
                        for (int j = 0; j < crystalCount; ++j) { // Utiliser j au lieu de i pour éviter le conflit
                            itsCrystals.push_back(new Crystal(pos, type));
                        }

                        if (ast->getSize() == LARGE) {
                            itsAsteroidVector.front()->push_back(new asteroid(MEDIUM, pos + QPointF(-10, 0), -1, false));
                            itsAsteroidVector.front()->push_back(new asteroid(MEDIUM, pos + QPointF(10, 0), 1, false));
                        } else if (ast->getSize() == MEDIUM) {
                            itsAsteroidVector.front()->push_back(new asteroid(SMALL, pos + QPointF(-5, 0), -1, false));
                            itsAsteroidVector.front()->push_back(new asteroid(SMALL, pos + QPointF(5, 0 ), 1, false));
                        }

                        itsAsteroidVector.front()->remove(ast);
                        delete ast; // Important : supprimer l'astéroïde de la mémoire
                    }
                    break; // on sort de la boucle astéroïdes, car cette balle est détruite
                }
            }
        }

        // --- Balle vs boss --- (seulement si la balle n'a pas été détruite)
        if (!bulletDestroyed && itsTitanBoss && bossRect.toRect().intersects(bulletRect) && !itsTitanBoss->getIsClimb())
        {
            itsTitanBoss->takeDamage(1);
            itsTitanBoss->setHitState(true);

            delete b;
            bullets.erase(bullets.begin() + i);
            bulletDestroyed = true;
        }
    }

    // === Collision : Vaisseau vs Astéroïdes ===
    if (!itsAsteroidVector.empty())
    {
        for (asteroid* ast : *itsAsteroidVector.front())
        {
            if (!ast) continue; // Vérifier que l'astéroïde n'est pas null

            QRectF rectF = ast->getQRectF();

            if (!std::isnan(rectF.x()) && !std::isnan(rectF.y()) && !std::isnan(rectF.width()) && !std::isnan(rectF.height()))
            {
                // Note : Assurez-vous que la variable "shipRect" est bien définie avant cette boucle.
                if (rectF.toRect().intersects(shipRect))
                {
                    qDebug() << "Vaisseau touché par un astéroïde !";

                    // Ajouter ici gestion dégâts du vaisseau
                    if (itsShip->getItsShield()>0)
                    {
                        itsShip->setItsShield(itsShip->getItsShield() -1);
                    }
                    else
                    {
                        isCheckColision = false;
                        emit signalShipHit();
                    }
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
        return; // SORTIR IMMÉDIATEMENT de checkCollision()
    }

    if (!itsCrystals.empty())
    {
        for (auto it = itsCrystals.begin(); it != itsCrystals.end(); /* pas d'incrément ici */ ) {
            Crystal* crystal = *it;

            if (crystal && crystal->getRect().intersects(shipRect)) { // On vérifie si crystal n'est pas nul
                emit crystalCollected(crystal->getType());
                delete crystal;
                it = itsCrystals.erase(it); // Méthode sûre pour supprimer et avancer
            } else {
                ++it; // On avance seulement si on n'a rien supprimé
            }
        }
    }
}




void Game::setupLevel(int level) // faire par rapport a une variable itsWorldLevel = 1, 2, 3
{
    // Nettoyer les anciens astéroïdes
    for (auto* underList : itsAsteroidVector) {
        for (asteroid* ast : *underList) {
            delete ast;
        }
        delete underList;
    }

    if (itsWorld == 2)
    {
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
    else if (itsWorld == 1)
    {
        switch (level) {
        case 1:
        {
            qDebug("setup lvl 1");
            std::list<asteroid *>* frstWave = new std::list<asteroid *>;
            std::list<asteroid *>* sndWave = new std::list<asteroid *>;
            std::list<asteroid *>* trdWave = new std::list<asteroid *>;

            frstWave->push_back(new asteroid(LARGE,  QPointF(10, 0), 1));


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
    else if (itsWorld == 3)
    {
        {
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



const std::list<Crystal*>& Game::getItsCrystals() const
{
    return itsCrystals;
}

void Game::setWeapon(Weapon* newWeapon)
{
    qDebug() << "[DEBUG] Game::setWeapon: Fonction appelée.";
    if (itsWeapon) {
        qDebug() << "[DEBUG] Game::setWeapon: Suppression de l'ancienne arme.";
        delete itsWeapon;
    }
    itsWeapon = newWeapon;
    // Affiche des informations sur la nouvelle arme pour confirmer que le pointeur a été mis à jour
    qDebug() << "[DEBUG] Game::setWeapon: Nouvelle arme assignée."
             << " | Dégâts:" << itsWeapon->getItsDamage()
             << " | Cadence (ms):" << itsWeapon->getShootSpeed();


    // On vérifie si le timer de tir est actif
    if (itsShootTimer->isActive()) {
        qDebug() << "[DEBUG] Game::setWeapon: Le timer de tir est actif. Redémarrage avec la nouvelle cadence.";
        itsShootTimer->stop();
        itsShootTimer->start(itsWeapon->getShootSpeed());
    } else {
        qDebug() << "[DEBUG] Game::setWeapon: Le timer de tir n'est pas actif. La nouvelle cadence sera utilisée au prochain tir.";
    }
}
