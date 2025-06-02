#include "gameegypt.h"

gameEgypt::gameEgypt(QWidget *parent)
    : QWidget{parent}
{

}

void gameEgypt::keyPressEvent(QKeyEvent *event) {
    if (event->key() == Qt::Key_Escape) {
        qDebug() << "Escape pressé !";
        emit goToPause();
    }
}
