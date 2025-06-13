#ifndef GAMEALASKA_H
#define GAMEALASKA_H

#include <QObject>
#include <QWidget>
#include <QString>
#include <QTimer>
#include <QKeyEvent>
#include <QDebug>
#include <QPainter>
#include <QTimer>
#include "game.h"
#include "machinegun.h"
#include <utility> // pour std::pair
#include <QMovie>
#include <list>


class gameAlaska : public QWidget
{
    Q_OBJECT
public:
    explicit gameAlaska(QWidget *parent = nullptr);
    void startGame(int lvl);
    void restartGame();
    void deleteGame();


protected:
    /**
     * @brief Overrides the paint event to draw the GUI components.
     *
     * @param event The paint event.
     */
    void paintEvent(QPaintEvent *event) override;

    /**
     * @brief Overrides the key press event to handle user input.
     *
     * @param event The key event.
     */
    void keyPressEvent(QKeyEvent * event) override;

    /**
     * @brief Overrides the key release event to handle user input.
     *
     * @param event The key event.
     */
    void keyReleaseEvent(QKeyEvent *event) override;

    void keyPressEventSpace(QKeyEvent *event) ;


signals:
    void goToPause();
    void signalKilled();
    void signalWin();
    void crystalCollected(CrystalType type);
    void signalNextLvlUnlocked(int lvl);


private:
    Game *itsGame;
    QTimer *itsTimer;
    int itsLevel;
    int score = 0;
    double base_speed = 2.0;
    int base_fireRate = 50;
    int base_damage = 20;
    int base_shield = 0;
    int base_cannon = 0;
    const int alaskaWorldID = 2;
    /**
     * @brief Draws the obstacles on the GUI.
     *
     * @param aPainter The QPainter object used for drawing.
     */
    void drawShip(QPainter * aPainter);
    QPixmap shipImage;

    void drawAsteroid(QPainter * aPainter);
    QPixmap largeAsteroidTexture;
    QPixmap mediumAsteroidTexture;
    QPixmap smallAsteroidTexture;

    void drawCrystals(QPainter * aPainter);
    QPixmap greenCrystalTexture;
    QPixmap blueCrystalTexture;
    QPixmap redCrystalTexture;

    void drawExplosions(QPainter * aPainter);
    std::list<std::pair<QPointF, QMovie*>> activeExplosions;


    void drawTitanBoss(QPainter * aPainter);
    QPixmap baseTitanBoss;
    QPixmap damagedTitanBoss;
    QPixmap invincibleTitanBoss;

    void drawBullet(QPainter * aPainter);
    void drawScore(QPainter * aPainter);
    void drawLevel(QPainter * aPainter);

    QString itsSelectedWeaponName = "MachineGun";

public slots:
    void resumeGame();  // slot pour reprendre le jeu
    void onExplosion(QPointF position);
    void onWeaponChanged(const QString& weaponName);




};
#endif // GAMEALASKA_H
