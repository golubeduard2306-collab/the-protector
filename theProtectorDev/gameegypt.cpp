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

void gameEgypt::keyPressEvent(QKeyEvent *event) {
    if (event->key() == Qt::Key_Escape) {
        qDebug() << "Escape pressé !";
        emit goToPause();
    }
    // Appel la méthode de base pour propager l'événement si nécessaire
    QWidget::keyPressEvent(event);
}


