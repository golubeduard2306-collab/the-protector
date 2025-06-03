#include "viewmanager.h"

ViewManager::ViewManager(QWidget *parent)
    : QWidget(parent)
{
    EgyptChoiceUI = new ChooseLevelEgyptMenu();
    WorldChoiceUI = new ChooseWorldMenu();
    EgyptGameUI = new gameEgypt();
    lostMenuUI = new LostMenuStoryMode();
    pausedUI = new pauseMenu();
    playedUI = new playMenu();
    savedUI = new SaveMenu();
    settingsUI = new settingsMenu();
    startMenuUI = new startMenu();
    upgradeUI = new UpgradeMenu();
    winUI = new WinMenu();

    this->close();
    startMenuUI->show();
    connect(startMenuUI, &startMenu::goToPlaySignal, this, &ViewManager::goToPlay);

}

ViewManager::~ViewManager() {


}

void ViewManager::goToPlay()
{
    startMenuUI->close();
    playedUI->show();
}
