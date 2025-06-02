#include "viewmanager.h"
#include "pausemenu.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    pauseMenu w;
    w.show();
    return a.exec();
}
