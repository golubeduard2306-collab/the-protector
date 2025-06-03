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
public:
    ViewManager(QWidget *parent = nullptr);
    ~ViewManager();
};
#endif // VIEWMANAGER_H
