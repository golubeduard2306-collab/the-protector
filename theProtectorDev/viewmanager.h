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
#include "managedatabase.h"
#include "typeDef.h"
#include "chooselevelalaskamenu.h"
#include "chooselevelparismenu.h"
#include "gamealaska.h"
#include "gameparis.h"

class ViewManager : public QWidget
{
    Q_OBJECT
private:
    int parentMenuUI;
    int saveSlot;
    int worldChoose;
    ChooseLevelAlaskaMenu *AlaskaChoiceUI;
    ChooseLevelParisMenu *ParisChoiceUI;
    ChooseLevelEgyptMenu *EgyptChoiceUI;
    ChooseWorldMenu *WorldChoiceUI;
    gameEgypt *EgyptGameUI;
    gameAlaska *AlaskaGameUI;
    gameParis *ParisGameUI;
    LostMenuStoryMode *lostMenuUI;
    pauseMenu *pausedUI;
    playMenu *playedUI;
    SaveMenu *savedUI;
    settingsMenu *settingsUI;
    startMenu *startMenuUI;
    UpgradeMenu *upgradeUI;
    WinMenu *winUI;
    manageDatabase *SaveDatabase;

    int itsLvlUnlock = 1;

private slots:
    void goToPlay();
    void goToSettings();
    void goToQuit();
    void goToSaveMenu();
    void goToChooseWorld(int saveSlot);
    void goToUpgradeCW();
    void goToBack();
    void goToChooseLvlEgypt();
    void goToChooseLvlAlaska();
    void goToChooseLvlParis();
    void goToUpgradeE();
    void goToLvlEgypt(int lvl);
    void goToLvlAlaska(int lvl);
    void goToLvlParis(int lvl);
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
    void unlockedLevel(int lvl);
    void goToUpgradeW();
    void goToMainFromWin();
    void onWeaponSelectedInMenu(const QString& weaponName);

signals:
    void resumeEgyptGame();
    void weaponSelectedForGame(const QString& weaponName);

    void goToUpgradeA();
    void goToUpgradeP();

    void resumeEgyptGame();
    void resumeAlaskaGame();
    void resumeParisGame();
    

public:
    ViewManager(QWidget *parent = nullptr);
    ~ViewManager();
};
#endif // VIEWMANAGER_H
