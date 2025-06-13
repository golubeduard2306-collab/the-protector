#include "viewmanager.h"

ViewManager::ViewManager(QWidget *parent)
    : QWidget(parent)
{
    EgyptChoiceUI = new ChooseLevelEgyptMenu();
    AlaskaChoiceUI = new ChooseLevelAlaskaMenu();
    ParisChoiceUI = new ChooseLevelParisMenu();
    WorldChoiceUI = new ChooseWorldMenu();
    EgyptGameUI = new gameEgypt();
    AlaskaGameUI = new gameAlaska();
    ParisGameUI = new gameParis();
    lostMenuUI = new LostMenuStoryMode();
    pausedUI = new pauseMenu();
    playedUI = new playMenu();
    savedUI = new SaveMenu();
    settingsUI = new settingsMenu();
    startMenuUI = new startMenu();
    upgradeUI = new UpgradeMenu();
    winUI = new WinMenu();
    SaveDatabase = new manageDatabase();


    startMenuUI->show();
    connect(startMenuUI, &startMenu::goToPlaySignal, this, &ViewManager::goToPlay);
    connect(startMenuUI, &startMenu::goToSettSignal, this, &ViewManager::goToSettings);
    connect(startMenuUI, &startMenu::quitWindowSignal, this, &ViewManager::goToQuit);

    connect(settingsUI, &settingsMenu::settingsMenuBack, this, &ViewManager::goToBack);
    connect(settingsUI, &settingsMenu::signalMusicVolume, this, [this](double value){playedUI->getAudioOutput()->setVolume(value/100.0);});
    connect(settingsUI, &settingsMenu::signalMachinegunVolume, this, [this](double value){EgyptGameUI->getAudioOutput()->setVolume(value/100.0);});

    connect(playedUI, &playMenu::SaveMenu, this, &ViewManager::goToSaveMenu);
    connect(playedUI, &playMenu::StartMenu, this, &ViewManager::goToBack);

    connect(savedUI, &SaveMenu::backToPreviousPage, this, &ViewManager::goToBack);
    connect(savedUI, &SaveMenu::saveSlotSelected, this, &ViewManager::goToChooseWorld);

    connect(WorldChoiceUI, &ChooseWorldMenu::gameMenuRequested, this, &ViewManager::goToBack);
    connect(WorldChoiceUI, &ChooseWorldMenu::upgradeRequested, this, &ViewManager::goToUpgradeCW);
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
    connect(lostMenuUI, &LostMenuStoryMode::upgradeMenuRequested, this, &ViewManager::goToUpgradeE);
    connect(upgradeUI, &UpgradeMenu::weaponHasBeenSelected, this, &ViewManager::onWeaponSelectedInMenu);
    connect(this, &ViewManager::weaponSelectedForGame, EgyptGameUI, &gameEgypt::onWeaponChanged);

    connect(WorldChoiceUI, &ChooseWorldMenu::alaskaMenuRequested, this, &ViewManager::goToChooseLvlAlaska);
    connect(WorldChoiceUI, &ChooseWorldMenu::parisMenuRequested, this, &ViewManager::goToChooseLvlParis);

    connect(upgradeUI, &UpgradeMenu::backToPreviousPage, this, &ViewManager::goToBack);
    connect(upgradeUI, &UpgradeMenu::newSpeed, this, &ViewManager::increaseSpeed);
    connect(upgradeUI, &UpgradeMenu::newFireRate, this, &ViewManager::increaseFireRate);
    connect(upgradeUI, &UpgradeMenu::newDamage, this, &ViewManager::increaseDamage);
    connect(upgradeUI, &UpgradeMenu::newShield, this, &ViewManager::increaseShield);
    connect(upgradeUI, &UpgradeMenu::newCannon, this, &ViewManager::increaseCannon);

    connect(EgyptChoiceUI, &ChooseLevelEgyptMenu::backToWorldSelection, this, &ViewManager::goToBack);
    connect(EgyptChoiceUI, &ChooseLevelEgyptMenu::goToUpgradeMenu, this, &ViewManager::goToUpgradeE);
    connect(EgyptChoiceUI, &ChooseLevelEgyptMenu::levelSelected, this, &ViewManager::goToLvlEgypt);

    connect(AlaskaChoiceUI, &ChooseLevelAlaskaMenu::backToWorldSelection, this, &ViewManager::goToBack);
    connect(AlaskaChoiceUI, &ChooseLevelAlaskaMenu::goToUpgradeMenu, this, &ViewManager::goToUpgradeA);
    connect(AlaskaChoiceUI, &ChooseLevelAlaskaMenu::levelSelected, this, &ViewManager::goToLvlAlaska);

    connect(ParisChoiceUI, &ChooseLevelParisMenu::backToWorldSelection, this, &ViewManager::goToBack);
    connect(ParisChoiceUI, &ChooseLevelParisMenu::goToUpgradeMenu, this, &ViewManager::goToUpgradeP);
    connect(ParisChoiceUI, &ChooseLevelParisMenu::levelSelected, this, &ViewManager::goToLvlParis);

    connect(EgyptGameUI, &gameEgypt::goToPause, this, &ViewManager::goToPause);
    connect(EgyptGameUI, &gameEgypt::signalKilled, this, &ViewManager::goToLose);
    connect(EgyptGameUI, &gameEgypt::signalWin, this, &ViewManager::goToWin);
    connect(EgyptGameUI, &gameEgypt::signalNextLvlUnlocked, this, &ViewManager::unlockedLevel);

    connect(AlaskaGameUI, &gameAlaska::goToPause, this, &ViewManager::goToPause);
    connect(AlaskaGameUI, &gameAlaska::signalKilled, this, &ViewManager::goToLose);
    //connect(EgyptGameUI, &gameEgypt::signalWin, this, &ViewManager::goToWin);
    connect(AlaskaGameUI, &gameAlaska::signalNextLvlUnlocked, this, &ViewManager::unlockedLevel);

    connect(ParisGameUI, &gameParis::goToPause, this, &ViewManager::goToPause);
    connect(ParisGameUI, &gameParis::signalKilled, this, &ViewManager::goToLose);
    connect(ParisGameUI, &gameParis::signalNextLvlUnlocked, this, &ViewManager::unlockedLevel);

    connect(pausedUI, &pauseMenu::goToResumeGame, this, &ViewManager::goToResume);
    connect(pausedUI, &pauseMenu::goToRestartGame, this, &ViewManager::goToRestart);
    connect(pausedUI, &pauseMenu::goToQuitLevel, this, &ViewManager::goToQuitLvl);

    connect(this, &ViewManager::resumeEgyptGame, EgyptGameUI, &gameEgypt::resumeGame);
    connect(this, &ViewManager::resumeAlaskaGame, AlaskaGameUI, &gameAlaska::resumeGame);
    connect(this, &ViewManager::resumeParisGame, ParisGameUI, &gameParis::resumeGame);

    connect(lostMenuUI, &LostMenuStoryMode::chooseLevelRequested, this, &ViewManager::goToMain);
    connect(lostMenuUI, &LostMenuStoryMode::retryLevelRequested, this, &ViewManager::goToRetry);

    connect(winUI, &WinMenu::upgradeMenuRequested, this, &ViewManager::goToUpgradeW);
    connect(winUI, &WinMenu::quitToMainMenuRequested, this, &ViewManager::goToMainFromWin);

}

ViewManager::~ViewManager()
{
    delete EgyptChoiceUI;
    delete AlaskaChoiceUI;
    delete ParisChoiceUI;
    delete WorldChoiceUI;
    delete EgyptGameUI;
    delete AlaskaGameUI;
    delete ParisGameUI;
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

void ViewManager::goToChooseWorld(int Slot)
{
    saveSlot = Slot;
    savedUI->close();
    WorldChoiceUI->show();
    WorldChoiceUI->unlockedWorld(SaveDatabase->getIsData(saveSlot).itsWorld);
    WorldChoiceUI->setItsLevel(SaveDatabase->getIsData(saveSlot).itsLevel);
    EgyptChoiceUI->setItsLevel(SaveDatabase->getIsData(saveSlot).itsLevel);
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
        SaveDatabase->saveGame(saveSlot, WorldChoiceUI->getItsWorld(), EgyptChoiceUI->getItsLevel());
        SaveDatabase->closeDb();
        parentMenuUI = 4;
        break;
    case 6:
        EgyptChoiceUI->close();
        WorldChoiceUI->show();
        parentMenuUI = 5;
        break;
    case 7:
        upgradeUI->close();
        winUI->show();
        break;
    case 8:
        AlaskaChoiceUI->close();
        WorldChoiceUI->show();
        parentMenuUI = 5;
        break;
    case 9:
        ParisChoiceUI->close();
        WorldChoiceUI->show();
        parentMenuUI = 5;
        break;
    case 10:
        upgradeUI->close();
        AlaskaChoiceUI->show();
        parentMenuUI = 8;
        break;
    case 11:
        upgradeUI->close();
        ParisChoiceUI->show();
        parentMenuUI = 9;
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
    worldChoose = 1;
}

void ViewManager::goToChooseLvlAlaska()
{
    WorldChoiceUI->close();
    AlaskaChoiceUI->show();
    parentMenuUI = 8;
    worldChoose = 2;
}

void ViewManager::goToChooseLvlParis()
{
    WorldChoiceUI->close();
    ParisChoiceUI->show();
    parentMenuUI = 9;
    worldChoose = 3;
}

void ViewManager::goToUpgradeE()
{
    EgyptChoiceUI->close();
    lostMenuUI->close();
    upgradeUI->show();
    parentMenuUI = 1;
}

void ViewManager::goToUpgradeA()
{
    AlaskaChoiceUI->close();
    upgradeUI->show();
    parentMenuUI = 10;
}

void ViewManager::goToUpgradeP()
{
    ParisChoiceUI->close();
    upgradeUI->show();
    parentMenuUI = 11;
}

void ViewManager::goToLvlEgypt(int lvl)
{
    EgyptChoiceUI->close();
    playedUI->getMusic()->stop();
    EgyptGameUI->show();
    EgyptGameUI->startGame(lvl);
}

void ViewManager::goToLvlAlaska(int lvl)
{
    AlaskaChoiceUI->close();
    AlaskaGameUI->show();
    AlaskaGameUI->startGame(lvl);
}

void ViewManager::goToLvlParis(int lvl)
{
    ParisChoiceUI->close();
    ParisGameUI->show();
    ParisGameUI->startGame(lvl);
}

void ViewManager::goToPause()
{
    switch (worldChoose) {
    case 1:
        EgyptGameUI->close();
        break;
    case 2:
        AlaskaGameUI->close();
        break;
    case 3:
        ParisGameUI->close();
        break;
    default:
        break;
    }
    pausedUI->show();
}

void ViewManager::goToResume()
{
    pausedUI->close();
    switch (worldChoose) {
    case 1:
        emit resumeEgyptGame();
        EgyptGameUI->show();
        break;
    case 2:
        emit resumeAlaskaGame();
        AlaskaGameUI->show();
        break;
    case 3:
        emit resumeParisGame();
        ParisGameUI->show();
        break;
    default:
        break;
    }

}

void ViewManager::goToRestart()
{
    pausedUI->close();
    switch (worldChoose) {
    case 1:
        EgyptGameUI->show();
        EgyptGameUI->restartGame();
        break;
    case 2:
        AlaskaGameUI->show();
        AlaskaGameUI->restartGame();
        break;
    case 3:
        ParisGameUI->show();
        ParisGameUI->restartGame();
        break;
    default:
        break;
    }
}

void ViewManager::goToQuitLvl()
{
    pausedUI->close();
    switch (worldChoose) {
    case 1:
        EgyptChoiceUI->show();
        parentMenuUI = 6;
        break;
    case 2:
        AlaskaChoiceUI->show();
        parentMenuUI = 8;
        break;
    case 3:
        ParisChoiceUI->show();
        parentMenuUI = 9;
        break;
    default:
        break;
    }

}


void ViewManager::goToLose()
{
    switch (worldChoose) {
    case 1:
        EgyptGameUI->close();
        EgyptGameUI->deleteGame();
        lostMenuUI->show();
        break;
    case 2:
        AlaskaGameUI->close();
        AlaskaGameUI->deleteGame();
        lostMenuUI->show();
        break;
    case 3:
        ParisGameUI->close();
        ParisGameUI->deleteGame();
        lostMenuUI->show();
        break;
    default:
        break;
    }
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
    switch (worldChoose) {
    case 1:
        EgyptChoiceUI->show();
        break;
    case 2:
        AlaskaChoiceUI->show();
        break;
    case 3:
        ParisChoiceUI->show();
        break;
    default:
        break;
    }
}

void ViewManager::goToRetry()
{
    lostMenuUI->close();
    switch (worldChoose) {
    case 1:
        EgyptGameUI->show();
        EgyptGameUI->restartGame();
        break;
    case 2:
        AlaskaGameUI->show();
        AlaskaGameUI->restartGame();
        break;
    case 3:
        ParisGameUI->show();
        ParisGameUI->restartGame();
        break;
    default:
        break;
    }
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
void ViewManager::unlockedLevel(int lvl)
{
    switch (worldChoose) {
    case 1:
        EgyptChoiceUI->unlockLevel(lvl);
        WorldChoiceUI->updateUnlockedLevelEgypt(lvl);
        break;
    case 2:
        AlaskaChoiceUI->unlockLevel(lvl);
        break;
    case 3:
        ParisChoiceUI->unlockLevel(lvl);
        break;
    default:
        break;
    }
}

void ViewManager::goToUpgradeW()
{
    winUI->close();
    upgradeUI->show();
    parentMenuUI = 7;
}

void ViewManager::goToMainFromWin()
{
    winUI->close();
    EgyptChoiceUI->show();
    parentMenuUI = 6;
}

void ViewManager::onWeaponSelectedInMenu(const QString& weaponName)
{
    qDebug() << "ViewManager a reçu le signal pour l'arme : " << weaponName;
    emit weaponSelectedForGame(weaponName);
}
