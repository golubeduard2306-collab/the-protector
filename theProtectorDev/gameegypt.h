#ifndef GAMEEGYPT_H
#define GAMEEGYPT_H

#include <QWidget>
#include <QTimer>
#include <QKeyEvent>
#include <QDebug>
#include <QPainter>
#include <QTimer>
#include "game.h"
#include "machinegun.h"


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

private:
    Game *itsGame;
    QTimer *itsTimer;
    int itsLevel;
    int score = 0;
    double itsSpeed = 4;
    int itsFireRate = 120;
    /**
     * @brief Draws the obstacles on the GUI.
     *
     * @param aPainter The QPainter object used for drawing.
     */
    void drawShip(QPainter * aPainter);
    void drawAsteroid(QPainter * aPainter);
    void drawTitanBoss(QPainter * aPainter);
    void drawBullet(QPainter * aPainter);
    void drawScore(QPainter * aPainter);
    void drawLevel(QPainter * aPainter);

public slots:
    void resumeGame();  // slot pour reprendre le jeu

};

#endif // GAMEEGYPT_H
