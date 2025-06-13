#ifndef GAMEEGYPT_H
#define GAMEEGYPT_H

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
#include <QMediaPlayer>
#include<QAudioOutput>



class gameEgypt : public QWidget
{
    Q_OBJECT
public:
    explicit gameEgypt(QWidget *parent = nullptr);
    void startGame(int lvl);
    void restartGame();
    void deleteGame();
    void setItsSpeed(double speed);
    void setItsFireRate(int fireRate);
    void setItsDamage(int damage);
    void setItsShield(int shield);
    void setItsCannon(int cannon);
    QAudioOutput *getAudioOutput();
    QMediaPlayer *getEgypteMusic();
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
    double itsSpeed = 4;
    int itsFireRate = 120;
    int itsDamage = 2;
    int itsShield = 0;
    int itsCannon = 0;
    const int egyptWorldID = 1;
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
    QMediaPlayer *machinegun;
    QMediaPlayer *EgypteSond;
    QAudioOutput *audioOutput;
    QAudioOutput *audioOutput2;

    QString itsSelectedWeaponName = "MachineGun";

public slots:
    void resumeGame();  // slot pour reprendre le jeu
    void onExplosion(QPointF position);
    void onWeaponChanged(const QString& weaponName);




};

#endif // GAMEEGYPT_H
