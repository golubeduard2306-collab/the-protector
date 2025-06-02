#include "viewmanager.h"
#include "settingsmenu.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    settingsMenu w;
    w.show();
    return a.exec();
}
