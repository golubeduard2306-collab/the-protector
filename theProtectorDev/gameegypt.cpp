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

void gameEgypt::startGame()
{
    itsGame = new Game(width(), height());

    itsTimer = new QTimer(this);
    connect(itsTimer, SIGNAL(timeout()), this, SLOT(update()));
    itsTimer->start(17); // Update every 40 milliseconds. 25 times per second
}

void gameEgypt::restartGame()
{
    delete itsGame;
    delete itsTimer;

    itsGame = new Game(width(), height());

    itsTimer = new QTimer(this);
    connect(itsTimer, SIGNAL(timeout()), this, SLOT(update()));
    itsTimer->start(17); // Update every 40 milliseconds. 25 times per second
}

void gameEgypt::keyPressEvent(QKeyEvent *event) {
    if (event->key() == Qt::Key_Escape) {
        // qDebug() << "Escape pressé !";
        emit goToPause();
    }
    if (event->key() == Qt::Key_Right) {
        // qDebug() << "Right pressé !";
        itsGame->getItsShip()->moveRight(true);
        itsGame->setItsMoveRight(true);
    }
    if (event->key() == Qt::Key_Left) {
        // qDebug() << "Left pressé !";
        itsGame->getItsShip()->moveLeft(true);
        itsGame->setItsMoveLeft(true);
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
        itsGame->getItsShip()->moveLeft(false);
        itsGame->setItsMoveLeft(0);
    }
    if (event->key() == Qt::Key_Right)
    {
        itsGame->getItsShip()->moveRight(false);
        itsGame->setItsMoveRight(0);
    }
}

void gameEgypt::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);

    QPainter painter(this);

    drawShip(&painter);
    drawAsteroid(&painter);
}

void gameEgypt::drawShip(QPainter * aPainter)
{
    aPainter->setPen(Qt::blue);
    aPainter->setBrush(Qt::SolidPattern);

    aPainter->drawRect(itsGame->getItsShip()->getRect());
}


void gameEgypt::drawAsteroid(QPainter * aPainter)
{
    aPainter->setPen(Qt::red);
    aPainter->setBrush(Qt::red);

    aPainter->drawEllipse(itsGame->getItsAsteroid()->getQRectF());
}

