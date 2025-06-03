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

private slots:
    void goToPlay();
    void goToSettings();
    void goToQuit();
    void goToSaveMenu();
    void goToBackSettings();
    void goToBackSave();
    void goToChooseWorld();
    void goToBackChooseWorld();
    void goToUpgradeCW();
    void goToBackUpgrade();
    void goToChooseLvlEgypt();
    void goToBackChooseEgypt();
    void goToUpgradeE();
    void goToLvl11();
    void goToPause();
    void goToResume();
    void goToQuitLvl();


public:
    ViewManager(QWidget *parent = nullptr);
    ~ViewManager();
};
#endif // VIEWMANAGER_H
