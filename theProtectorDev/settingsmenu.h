#ifndef SETTINGSMENU_H
#define SETTINGSMENU_H

#include <QWidget>
#include <QVBoxLayout>
#include <QPushButton>
#include <QSlider>
#include <QLabel>      // <-- NOUVEAU : Pour les titres et labels de volume
#include <QMovie>      // <-- NOUVEAU : Pour le GIF
#include <QGridLayout> // <-- NOUVEAU : Pour la superposition du GIF et du contenu

class settingsMenu : public QWidget
{
    Q_OBJECT
public:
    explicit settingsMenu(QWidget *parent = nullptr);
    ~settingsMenu();

signals:
    void settingsMenuBack();
    void signalMusicVolume(double volume);
    void signalMachinegunVolume(double volume);

private:
    // NOUVEAU : Membres pour le fond animé
    QLabel *backgroundGifLabel;
    QMovie *backgroundMovie;

    // Boutons et Sliders existants
    QPushButton *backButton;
    QSlider *musicSlider;
    QSlider *sfxSlider;

    // NOUVEAU : Labels pour le titre et les noms des sliders
    QLabel *titleLabel;   // "SETTINGS"
    QLabel *musicLabel;   // "Music Volume"
    QLabel *sfxLabel;     // "SFX Volume"

    // NOUVEAU : Layout principal pour le contenu
    QVBoxLayout *contentLayout; // Renommé de 'layout' pour être membre et plus clair

    // NOUVEAU : Méthode utilitaire pour configurer le fond animé
    void setupAnimatedBackground(const QString &gifPath);

    // NOUVEAU : Méthodes de configuration de l'UI et du style
    void setupUi();
    void applyStyling();


private slots:
    void goToBackSignal();
    // Tu peux ajouter des slots pour la valeur des sliders ici si tu veux des actions
    // void onMusicSliderValueChanged(int value);
    // void onSfxSliderValueChanged(int value);
};

#endif // SETTINGSMENU_H
