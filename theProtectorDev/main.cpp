#include "viewmanager.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    ViewManager w;
    w.show();
    return a.exec();
}
