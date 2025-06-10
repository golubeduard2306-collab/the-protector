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

    startMenuUI->show();
    connect(startMenuUI, &startMenu::goToPlaySignal, this, &ViewManager::goToPlay);
    connect(startMenuUI, &startMenu::goToSettSignal, this, &ViewManager::goToSettings);
    connect(startMenuUI, &startMenu::quitWindowSignal, this, &ViewManager::goToQuit);
    connect(settingsUI, &settingsMenu::settingsMenuBack, this, &ViewManager::goToBack);
    connect(playedUI, &playMenu::SaveMenu, this, &ViewManager::goToSaveMenu);
    connect(playedUI, &playMenu::StartMenu, this, &ViewManager::goToBack);
    connect(savedUI, &SaveMenu::backToPreviousPage, this, &ViewManager::goToBack);
    connect(savedUI, &SaveMenu::saveSlotSelected, this, &ViewManager::goToChooseWorld);
    connect(WorldChoiceUI, &ChooseWorldMenu::gameMenuRequested, this, &ViewManager::goToBack);
    connect(WorldChoiceUI, &ChooseWorldMenu::upgradeRequested, this, &ViewManager::goToUpgradeCW);
    connect(upgradeUI, &UpgradeMenu::backToPreviousPage, this, &ViewManager::goToBack);
    connect(WorldChoiceUI, &ChooseWorldMenu::egyptMenuRequested, this, &ViewManager::goToChooseLvlEgypt);
    connect(EgyptChoiceUI, &ChooseLevelEgyptMenu::backToWorldSelection, this, &ViewManager::goToBack);
    connect(EgyptChoiceUI, &ChooseLevelEgyptMenu::goToUpgradeMenu, this, &ViewManager::goToUpgradeE);
    connect(EgyptChoiceUI, &ChooseLevelEgyptMenu::levelSelected, this, &ViewManager::goToLvl);
    connect(EgyptGameUI, &gameEgypt::goToPause, this, &ViewManager::goToPause);
    connect(pausedUI, &pauseMenu::goToResumeGame, this, &ViewManager::goToResume);
    connect(pausedUI, &pauseMenu::goToRestartGame, this, &ViewManager::goToRestart);
    connect(pausedUI, &pauseMenu::goToQuitLevel, this, &ViewManager::goToQuitLvl);
    connect(this, &ViewManager::resumeEgyptGame, EgyptGameUI, &gameEgypt::resumeGame);
    connect(EgyptGameUI, &gameEgypt::signalKilled, this, &ViewManager::goToLose);
    connect(EgyptGameUI, &gameEgypt::signalWin, this, &ViewManager::goToWin);
    connect(lostMenuUI, &LostMenuStoryMode::chooseLevelRequested, this, &ViewManager::goToMain);
    connect(lostMenuUI, &LostMenuStoryMode::retryLevelRequested, this, &ViewManager::goToRetry);
    connect(upgradeUI, &UpgradeMenu::newSpeed, this, &ViewManager::increaseSpeed);
    connect(upgradeUI, &UpgradeMenu::newFireRate, this, &ViewManager::increaseFireRate);
    connect(upgradeUI, &UpgradeMenu::newDamage, this, &ViewManager::increaseDamage);
    connect(upgradeUI, &UpgradeMenu::newShield, this, &ViewManager::increaseShield);
    connect(upgradeUI, &UpgradeMenu::newCannon, this, &ViewManager::increaseCannon);

}

ViewManager::~ViewManager()
{
    delete EgyptChoiceUI;
    delete WorldChoiceUI;
    delete EgyptGameUI;
    delete lostMenuUI;
    delete pausedUI;
    delete playedUI;
    delete savedUI;
    delete settingsUI;
    delete startMenuUI;
    delete upgradeUI;
    delete winUI;
}

void ViewManager::goToPlay()
{
    startMenuUI->close();
    playedUI->show();
    parentMenuUI = 2;
}

void ViewManager::goToSettings()
{
    startMenuUI->close();
    settingsUI->show();
    parentMenuUI = 3;
}

void ViewManager::goToQuit()
{
    startMenuUI->close();
    exit(0);
}

void ViewManager::goToSaveMenu()
{
    playedUI->close();
    savedUI->show();
    parentMenuUI = 4;
}

void ViewManager::goToChooseWorld()
{
    savedUI->close();
    WorldChoiceUI->show();
    parentMenuUI = 5;
}

void ViewManager::goToUpgradeCW()
{
    WorldChoiceUI->close();
    upgradeUI->show();
    parentMenuUI = 0;
}

void ViewManager::goToBack()
{

    switch (parentMenuUI)
    {
    case 0:
        upgradeUI->close();
        WorldChoiceUI->show();
        parentMenuUI = 5;
        break;
    case 1:
        upgradeUI->close();
        EgyptChoiceUI->show();
        parentMenuUI = 6;
        break;
    case 2:
        playedUI->close();
        startMenuUI->show();
        break;
    case 3:
        settingsUI->close();
        startMenuUI->show();
        break;
    case 4:
        savedUI->close();
        playedUI->show();
        parentMenuUI = 2;
        break;
    case 5:
        WorldChoiceUI->close();
        savedUI->show();
        parentMenuUI = 4;
        break;
    case 6:
        EgyptChoiceUI->close();
        WorldChoiceUI->show();
        parentMenuUI = 5;
        break;
    default:
        break;
    }
}

void ViewManager::goToChooseLvlEgypt()
{
    WorldChoiceUI->close();
    EgyptChoiceUI->show();
    parentMenuUI = 6;

}

void ViewManager::goToUpgradeE()
{
    EgyptChoiceUI->close();
    upgradeUI->show();
    parentMenuUI = 1;
}

void ViewManager::goToLvl(int lvl)
{
    EgyptChoiceUI->close();
    EgyptGameUI->show();
    EgyptGameUI->startGame(lvl);
}

void ViewManager::goToPause()
{
    EgyptGameUI->close();
    pausedUI->show();
}

void ViewManager::goToResume()
{
    pausedUI->close();
    emit resumeEgyptGame();
    EgyptGameUI->show();
}

void ViewManager::goToRestart()
{
    pausedUI->close();
    EgyptGameUI->show();
    EgyptGameUI->restartGame();
}

void ViewManager::goToQuitLvl()
{
    pausedUI->close();
    EgyptChoiceUI->show();
    parentMenuUI = 6;
}


void ViewManager::goToLose()
{
    EgyptGameUI->close();
    EgyptGameUI->deleteGame();
    qDebug("goToLose");
    lostMenuUI->show();
}

void ViewManager::goToWin()
{
    EgyptGameUI->close();
    EgyptGameUI->deleteGame();
    qDebug("goToWin");
    winUI->show();
}

void ViewManager::goToMain()
{
    lostMenuUI->close();
    EgyptChoiceUI->show();
}

void ViewManager::goToRetry()
{
    lostMenuUI->close();
    EgyptGameUI->show();
    EgyptGameUI->restartGame();
}

void ViewManager::increaseSpeed(double speed)
{
    EgyptGameUI->setItsSpeed(speed);
}

void ViewManager::increaseFireRate(int fireRate)
{
    EgyptGameUI->setItsFireRate(fireRate);
}

void ViewManager::increaseDamage(int damage)
{
    EgyptGameUI->setItsDamage(damage);
}

void ViewManager::increaseShield(int shield)
{
    EgyptGameUI->setItsShield(shield);
}

void ViewManager::increaseCannon(int cannon)
{
    EgyptGameUI->setItsCannon(cannon);
}
