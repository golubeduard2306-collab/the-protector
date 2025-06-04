#ifndef PAUSEMENU_H
#define PAUSEMENU_H

#include <QObject>
#include <QWidget>
#include <QVBoxLayout>
#include <QPushButton>
#include <QDebug>
#include <QKeyEvent>

class pauseMenu : public QWidget
{
    Q_OBJECT
public:
    explicit pauseMenu(QWidget *parent = nullptr);

protected:
    /**
     * @brief Overrides the key press event to handle user input.
     *
     * @param event The key event.
     */
    void keyPressEvent(QKeyEvent * event) override;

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
