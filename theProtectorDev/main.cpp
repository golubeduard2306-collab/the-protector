#include "viewmanager.h"
#include "gameegypt.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    gameEgypt w;
    w.show();
    return a.exec();
}
