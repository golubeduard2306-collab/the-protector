#ifndef WINMENU_H
#define WINMENU_H

#include <QWidget>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>

class WinMenu : public QWidget
{
    Q_OBJECT

public:
    explicit WinMenu(QWidget *parent = nullptr);
    ~WinMenu();

    void setLevelCompleted(const QString &levelName, int score = -1);

public slots:
    void NextLvl();
    void GoToUprgade();
    void Quit();

signals:
    void nextLevelRequested();
    void upgradeMenuRequested();
    void quitToMainMenuRequested();

private:
    void setupUi();
    void applyStyling();

    QLabel *titleLabel;
    QLabel *levelInfoLabel;
    QLabel *scoreInfoLabel;

    QPushButton *itsNextLvl;
    QPushButton *itsUprgade;
    QPushButton *itsQuit;

    QVBoxLayout *mainLayout;
    QHBoxLayout *buttonsLayout;
};

#endif // WINMENU_H // Changé ici
