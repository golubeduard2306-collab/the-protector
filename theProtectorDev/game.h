#ifndef GAME_H
#define GAME_H

#include <QObject>
#include <QString>
#include <QTimer>
#include <vector>
#include <QRandomGenerator> // pour la direction aléatoire
#include <random>
#include "ship.h"
#include "asteroid.h"
#include "titanboss.h"
#include "bullet.h"
#include "machinegun.h"
#include "crystal.h"
#include "weapon.h"

#include <QElapsedTimer> // Pour le chronomètre
#include <utility>       // Pour std::pair



class Game : public QObject
{
    Q_OBJECT
private:
    Ship *itsShip;
    TitanBoss *itsTitanBoss = nullptr;
    Weapon* itsWeapon;
    QTimer* itsLevelUpTimer;
    QTimer* itsShipTimer;
    QTimer* itsAsteroidTimer;
    QTimer* itsShootTimer;
    QTimer* itsBulletTimer;
    QTimer* itsPhaseBossTimer;
    QTimer* itsBossTimer;
    QTimer* itsCrystalTimer;


    int itsLevelWidth;
    int itsLevelBottom;
    int itsLevel;
    double itsMoveSpeed;
    int itsFireRate;
    int itsDamage;
    int itsShield;
    int itsCannon;
    int itsWorld;

    bool isPaused = false;
    bool isCheckColision = true;
    std::list<std::list<asteroid *>*> itsAsteroidVector;

    std::list<Crystal*> itsCrystals;

public:
    Game(int LevelWidth, int LevelBottom, int level, double speed, int fireRate, int damage, int shield, int cannon, int world, const QString& initialWeaponName, QObject *parent = nullptr);
    ~Game();
    Ship *getItsShip();
    TitanBoss *getItsTitanBoss();
    Weapon *getItsWeapon();

    void moveLeft(bool itsAction);
    void moveRight(bool itsAction);
    void startShooting();
    void stopShooting();

    void setWeapon(Weapon* newWeapon);

    const std::list<std::list<asteroid *>*>& getItsAsteroids() const;


    void setupLevel(int level);

    int getItsLvl();

    void checkCollision();
    void setPaused(bool paused);
    void randomWave();

    const std::list<Crystal*>& getItsCrystals() const;
    void gameloopCrystals();


private slots:
    void gameloopShip();
    void gameloopAsteroid();
    void gameloopBullet();
    void gameloopTitanBoss();

signals:
    void signalAsteroidDestroyed();  // Émettre un signal
    void signalShipHit();         // Signal déclenché en cas de collision vaisseau

    void signalNewLevel();

    void signalVictory();

    void explosionAt(QPointF position);

    void crystalCollected(CrystalType type);

};

#endif // GAME_H
