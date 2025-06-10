#ifndef VIEWMANAGER_H
#define VIEWMANAGER_H

#include <QWidget>
#include "chooselevelegyptmenu.h"
#include "chooseworldmenu.h"
#include "gameegypt.h"
#include "lostmenustory.h"
#include "pausemenu.h"
#include "playmenu.h"
#include "savemenu.h"
#include "settingsmenu.h"
#include "startmenu.h"
#include "upgrademenu.h"
#include "winmenu.h"

class ViewManager : public QWidget
{
    Q_OBJECT
private:
    int parentMenuUI;
    ChooseLevelEgyptMenu *EgyptChoiceUI;
    ChooseWorldMenu *WorldChoiceUI;
    gameEgypt *EgyptGameUI;
    LostMenuStoryMode *lostMenuUI;
    pauseMenu *pausedUI;
    playMenu *playedUI;
    SaveMenu *savedUI;
    settingsMenu *settingsUI;
    startMenu *startMenuUI;
    UpgradeMenu *upgradeUI;
    WinMenu *winUI;

    int itsLvlUnlock = 1;

private slots:
    void goToPlay();
    void goToSettings();
    void goToQuit();
    void goToSaveMenu();
    void goToChooseWorld();
    void goToUpgradeCW();
    void goToBack();
    void goToChooseLvlEgypt();
    void goToUpgradeE();
    void goToLvl(int lvl);
    void goToPause();
    void goToResume();
    void goToRestart();
    void goToQuitLvl();
    void goToLose();
    void goToWin();
    void goToMain();
    void goToRetry();
    void increaseSpeed(double speed);
    void increaseFireRate(int fireRate);
    void increaseDamage(int damage);
    void increaseShield(int shield);
    void increaseCannon(int cannon);

signals:
    void resumeEgyptGame();



public:
    ViewManager(QWidget *parent = nullptr);
    ~ViewManager();
};
#endif // VIEWMANAGER_H
