#include "viewmanager.h"
#include "chooseworldmenu.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    // ViewManager w;
    // w.show();
    ChooseWorldMenu worldMenu;
    worldMenu.show();
    return a.exec();
}
