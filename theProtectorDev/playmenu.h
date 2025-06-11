#ifndef PLAYMENU_H
#define PLAYMENU_H


#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QMovie>
#include <QMediaPlayer>
#include <QAudioOutput>

class playMenu : public QWidget
{
    Q_OBJECT
public:
    explicit playMenu(QWidget *parent = nullptr); // Constructeur
    ~playMenu(); // Destructeur
    QAudioOutput *getAudioOutput();
    QMediaPlayer *getMusic();


private:
    // Ajoute un QLabel pour le fond animé et un QMovie
    QLabel *backgroundGifLabel; // Le label qui affichera le GIF
    QMovie *backgroundMovie;    // L'objet QMovie pour gérer l'animation


    QLabel *chooseMode;
    QPushButton *storyMode;
    QPushButton *duoMode;
    QPushButton *endlessMode;
    QPushButton *itsBackButton;

    // Le layout principal de cette page
    QVBoxLayout *mainLayout; // Par exemple, un layout vertical
    QHBoxLayout *bottomButtonsLayout;

    // Méthode pour configurer l'interface de cette page
    void setupUi();

    // Permet de jouer le son d'arrière plan
    QMediaPlayer *music;
    QAudioOutput *audioOutput;
private slots:

    void goToSaveMenuSignal();
    void goToDuoMenuSignal();
    void goToEndlessMenuSignal();
    void goToStartMenu(); //back



signals:

    void SaveMenu();
    void DuoMenu();
    void EndlessMenu();
    void StartMenu();

};

#endif // PLAYMENU_H
