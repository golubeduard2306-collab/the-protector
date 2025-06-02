#include "viewmanager.h"
#include "startmenu.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    startMenu w;
    w.show();
    return a.exec();
}
