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
    connect(startMenuUI, &startMenu::goToSettSignal, this, &ViewManager::goToSettings);
    connect(startMenuUI, &startMenu::quitWindowSignal, this, &ViewManager::goToQuit);
    connect(settingsUI, &settingsMenu::settingsMenuBack, this, &ViewManager::goToBackSettings);
    connect(playedUI, &playMenu::SaveMenu, this, &ViewManager::goToSaveMenu);
    connect(savedUI, &SaveMenu::backToPreviousPage, this, &ViewManager::goToBackSave);
    connect(savedUI, &SaveMenu::saveSlotSelected, this, &ViewManager::goToChooseWorld);
    connect(WorldChoiceUI, &ChooseWorldMenu::gameMenuRequested, this, &ViewManager::goToBackChooseWorld);
    connect(WorldChoiceUI, &ChooseWorldMenu::upgradeRequested, this, &ViewManager::goToUpgradeCW);
    connect(upgradeUI, &UpgradeMenu::backToPreviousPage, this, &ViewManager::goToBackUpgradeCW);
    connect(WorldChoiceUI, &ChooseWorldMenu::egyptMenuRequested, this, &ViewManager::goToChooseLvlEgypt);
    connect(EgyptChoiceUI, &ChooseLevelEgyptMenu::backToWorldSelection, this, &ViewManager::goToBackChooseEgypt);


}

ViewManager::~ViewManager()
{

}

void ViewManager::goToPlay()
{
    startMenuUI->close();
    playedUI->show();
}

void ViewManager::goToSettings()
{
    startMenuUI->close();
    settingsUI->show();
}

void ViewManager::goToQuit()
{
    startMenuUI->close();
    exit(0);
}

void ViewManager::goToBackSettings()
{
    settingsUI->close();
    startMenuUI->show();
}

void ViewManager::goToSaveMenu()
{
    playedUI->close();
    savedUI->show();
}

void ViewManager::goToBackSave()
{
    savedUI->close();
    playedUI->show();
}

void ViewManager::goToChooseWorld()
{
    savedUI->close();
    WorldChoiceUI->show();
}

void ViewManager::goToBackChooseWorld()
{
    WorldChoiceUI->close();
    savedUI->show();
}

void ViewManager::goToUpgradeCW()
{
    WorldChoiceUI->close();
    upgradeUI->show();
}

void ViewManager::goToBackUpgradeCW()
{
    upgradeUI->close();
    WorldChoiceUI->show();
}

void ViewManager::goToChooseLvlEgypt()
{
    WorldChoiceUI->close();
    EgyptChoiceUI->show();
}

void ViewManager::goToBackChooseEgypt()
{
    EgyptChoiceUI->close();
    WorldChoiceUI->show();
}

void ViewManager::goToUpgradeE()
{
    EgyptChoiceUI->close();
    upgradeUI->show();
}
