#ifndef VIEWMANAGER_H
#define VIEWMANAGER_H

#include <QWidget>

class ViewManager : public QWidget
{
    Q_OBJECT

public:
    ViewManager(QWidget *parent = nullptr);
    ~ViewManager();
};
#endif // VIEWMANAGER_H
