#ifndef PAUSEMENU_H
#define PAUSEMENU_H

#include <QObject>
#include <QWidget>
#include <QVBoxLayout>
#include <QPushButton>
#include <QDebug>

class pauseMenu : public QWidget
{
    Q_OBJECT
public:
    explicit pauseMenu(QWidget *parent = nullptr);

private:
    QPushButton *resumeButton;
    QPushButton *restartButton;
    QPushButton *quitLevelButton;

signals:
    void goToResumeGame();
    void goToRestartGame();
    void goToQuitLevel();

private slots:
    void resumeGameSignal();
    void restartGameSignal();
    void quitLevelSignal();
};

#endif // PAUSEMENU_H
