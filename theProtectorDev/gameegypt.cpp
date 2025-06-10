#include "gameegypt.h"
#include <QDebug>
#include <QPixmap>   // Pour les images
#include <QPalette>  // Pour l'arrière-plan
#include <QKeyEvent>
#include <QApplication>

gameEgypt::gameEgypt(QWidget *parent)
    : QWidget(parent)
{
    setFixedSize(960, 540);
    setAutoFillBackground(true); // Indispensable pour que la QPalette applique le fond

    // --- Configuration de l'arrière-plan avec l'image backEgypt ---
    QString backgroundImagePath = ":/images/images/backEgyptGame.jpg";
    QPixmap backgroundPixmap(backgroundImagePath);

    if (backgroundPixmap.isNull()) {
        qWarning() << "ERREUR: L'image de fond 'backEgyptGame.jpg' n'a pas pu être chargée. Vérifiez le chemin et le .qrc :" << backgroundImagePath;
    } else {
        // Redimensionne l'image pour qu'elle corresponde exactement à la taille fixe de la fenêtre.
        QPixmap scaledPixmap = backgroundPixmap.scaled(size(), Qt::KeepAspectRatioByExpanding, Qt::SmoothTransformation);

        QPalette palette;
        // Applique le pixmap à la couleur de fond du rôle "Window" (le fond du widget)
        palette.setBrush(QPalette::Window, scaledPixmap);
        setPalette(palette); // Applique cette palette à ton widget gameEgypt
    }
    // --- Fin de la configuration de l'arrière-plan ---
}

void gameEgypt::startGame(int lvl)
{
    itsGame = new Game(width(), height(), lvl);
    itsLevel = lvl;

    // connect the signal when a asteroid is destroyed
    connect(itsGame, &Game::signalAsteroidDestroyed, [this]() {
        score += 1000;
        qDebug() << "Score actuel :" << score;
        update();  // Forcer le repaint
    });

    connect(itsGame, &Game::signalShipHit, this, [this]() {emit signalKilled();});

    connect(itsGame, &Game::signalNewLevel, this, [this]() {qDebug("Signal");++itsLevel;});

    connect(itsGame, &Game::signalVictory, this, [this]() {emit signalWin();});

    itsTimer = new QTimer(this);
    connect(itsTimer, SIGNAL(timeout()), this, SLOT(update()));
    itsTimer->start(10); // Update every 40 milliseconds. 25 times per second
}

void gameEgypt::restartGame()
{
    if(!itsGame)
    {
        delete itsGame;
    }

    if (!itsTimer)
    {
        delete itsTimer;
    }

    score = 0;

    qDebug() << itsLevel;

    itsGame = new Game(width(), height(), itsLevel);

    connect(itsGame, &Game::signalShipHit, this, [this]() {emit signalKilled();});

    connect(itsGame, &Game::signalNewLevel, this, [this]() {qDebug("Signal");++itsLevel;});

    connect(itsGame, &Game::signalVictory, this, [this]() {emit signalWin();});

    itsTimer = new QTimer(this);
    connect(itsTimer, SIGNAL(timeout()), this, SLOT(update()));
    itsTimer->start(17); // Update every 40 milliseconds. 25 times per second
}

void gameEgypt::keyPressEvent(QKeyEvent *event) {
    if (event->key() == Qt::Key_Escape) {
        // qDebug() << "Escape pressé !";
        itsGame->setPaused(true);
        emit goToPause();
    }
    if (event->key() == Qt::Key_Right) {
        // qDebug() << "Right pressé !";
        itsGame->moveRight(true);
    }
    if (event->key() == Qt::Key_Left) {
        // qDebug() << "Left pressé !";
        itsGame->moveLeft(true);
    }
    if (event->key() == Qt::Key_Space) {
        itsGame->startShooting();
    }
}

/**
 * @brief Handles key release events.
 *
 * @param event The key event.
 */
void gameEgypt::keyReleaseEvent(QKeyEvent *event)
{
    if (event->key() == Qt::Key_Left)
    {
        itsGame->moveLeft(false);
    }
    if (event->key() == Qt::Key_Right)
    {
        itsGame->moveRight(false);
    }
    if (event->key() == Qt::Key_Space) {
        itsGame->stopShooting();
    }
}



void gameEgypt::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);

    QPainter painter(this);

    drawShip(&painter);
    drawAsteroid(&painter);
    drawBullet(&painter);
    drawScore(&painter);
    drawLevel(&painter);
    if(itsGame->getItsTitanBoss() != nullptr)
    {
        drawTitanBoss(&painter);
    }
}



void gameEgypt::drawShip(QPainter * aPainter)
{
    aPainter->setPen(Qt::blue);
    aPainter->setBrush(Qt::SolidPattern);

    aPainter->drawRect(itsGame->getItsShip()->getRect());
}

void gameEgypt::drawScore(QPainter * aPainter)
{
    aPainter->setPen(Qt::white);
    aPainter->setFont(QFont("Arial", 16, QFont::Bold));
    QString scoreText = QString("Score: %1").arg(score);
    aPainter->drawText(420, 30, scoreText);
}

void gameEgypt::drawLevel(QPainter * aPainter)
{
    if (itsLevel <= 4)
    {
    aPainter->setPen(Qt::white);
    aPainter->setFont(QFont("Arial", 16, QFont::Bold));
    QString levelText = QString("Level: %1").arg(itsLevel);
    aPainter->drawText(20, 30, levelText);
    }
    else
    {
        aPainter->setPen(Qt::white);
        aPainter->setFont(QFont("Arial", 16, QFont::Bold));
        QString levelText = QString("Level : BOSS");
        aPainter->drawText(20, 30, levelText);
    }
}


void gameEgypt::drawAsteroid(QPainter* aPainter)
{
    if (!itsGame->getItsAsteroids().empty())
    {
        const std::list<asteroid*>* asteroidList = itsGame->getItsAsteroids().front();

        for (asteroid* ast : *asteroidList)
        {
            if (!ast) continue; // pour eviter les crashs

            // Couleur selon la taille
            switch (ast->getSize()) {
            case LARGE:
                aPainter->setPen(Qt::red);
                aPainter->setBrush(Qt::red);
                break;
            case MEDIUM:
                aPainter->setPen(Qt::blue);
                aPainter->setBrush(Qt::blue);
                break;
            case SMALL:
                aPainter->setPen(Qt::green);
                aPainter->setBrush(Qt::green);
                break;
            }

            QRectF r = ast->getQRectF();

            aPainter->drawEllipse(r);
        }
    }
}

void gameEgypt::drawTitanBoss(QPainter *aPainter)
{
    TitanBoss* boss = itsGame->getItsTitanBoss();
    if (!boss) return;  // évite le crash si le boss n’existe pas

    if(itsGame->getItsTitanBoss()->getIsClimb())
    {
        aPainter->setPen(Qt::red);
        aPainter->setBrush(Qt::red);
    }
    else
    {
        aPainter->setPen(Qt::blue);
        aPainter->setBrush(Qt::blue);
    }
    aPainter->drawEllipse(boss->getItsTitanBoss());
}


void gameEgypt::drawBullet(QPainter* aPainter)
{
    aPainter->setPen(Qt::red);
    aPainter->setBrush(Qt::red);

    const std::vector<bullet*>& bullets = itsGame->getItsGun()->getBullets();

    for (bullet* b : bullets)
    {
        if (b)
            aPainter->drawRect(b->getRect());
    }
}


void gameEgypt::resumeGame() {
    if (itsGame) {
        itsGame->setPaused(false);
    }
}


void gameEgypt::deleteGame()
{
    qDebug("deleteGame");
    delete itsGame;
    itsGame = nullptr;
    qDebug("delete itsGame");
    delete itsTimer;
    itsTimer = nullptr;
    qDebug("delete itsTimer");
}
