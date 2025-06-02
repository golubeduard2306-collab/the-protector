#ifndef SETTINGSMENU_H
#define SETTINGSMENU_H

#include <QObject>
#include <QWidget>
#include <QVBoxLayout>
#include <QPushButton>
#include <QSlider>
#include <QDebug>

class settingsMenu : public QWidget
{
    Q_OBJECT
public:
    explicit settingsMenu(QWidget *parent = nullptr);

signals:
    void settingsMenuBack();

private:
    QPushButton *backButton;
    QSlider *musicSlider;
    QSlider *sfxSlider;


private slots:
    // void goToBackSignal();
};

#endif // SETTINGSMENU_H
