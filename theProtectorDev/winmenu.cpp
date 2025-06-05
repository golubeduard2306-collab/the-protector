#include "winmenu.h" // Changé ici
#include <QFont>
#include <QDebug>

WinMenu::WinMenu(QWidget *parent) // Changé ici
    : QWidget(parent)
{
    setFixedSize(960, 540);

    setupUi();
    applyStyling();

    connect(itsNextLvl, &QPushButton::clicked, this, &WinMenu::NextLvl);
    connect(itsUprgade, &QPushButton::clicked, this, &WinMenu::GoToUprgade);
    connect(itsQuit, &QPushButton::clicked, this, &WinMenu::Quit);
}

WinMenu::~WinMenu() // Changé ici
{
    // Qt gère la mémoire des enfants
}

void WinMenu::setupUi()
{
    mainLayout = new QVBoxLayout(this);
    buttonsLayout = new QHBoxLayout();

    titleLabel = new QLabel("VICTORY!", this);
    titleLabel->setAlignment(Qt::AlignCenter);

    levelInfoLabel = new QLabel("Level X-X completed!", this);
    levelInfoLabel->setAlignment(Qt::AlignCenter);

    scoreInfoLabel = new QLabel("", this);
    scoreInfoLabel->setAlignment(Qt::AlignCenter);
    scoreInfoLabel->setVisible(false);

    itsNextLvl = new QPushButton("NEXT LEVEL", this);
    itsUprgade = new QPushButton("UPGRADE", this);
    itsQuit = new QPushButton("MAIN MENU", this);

    buttonsLayout->addWidget(itsNextLvl);
    buttonsLayout->addWidget(itsUprgade);
    buttonsLayout->addWidget(itsQuit);

    mainLayout->addStretch(1);
    mainLayout->addWidget(titleLabel);
    mainLayout->addSpacing(15);
    mainLayout->addWidget(levelInfoLabel);
    mainLayout->addWidget(scoreInfoLabel);
    mainLayout->addStretch(1);
    mainLayout->addLayout(buttonsLayout);
    mainLayout->addStretch(1);

    setLayout(mainLayout);
}

void WinMenu::applyStyling()
{
    this->setStyleSheet(
        "QWidget { background-color: black; color: white; }"
        "QLabel { font-size: 22px; color: white; margin-bottom: 10px; }"
        "QPushButton { "
        "   background-color: #3D8C3D; color: white; border: 1px solid #5DAA5D;"
        "   border-radius: 18px; padding: 12px 20px; font-size: 16px; font-weight: bold; min-height: 45px;"
        "}"
        "QPushButton:hover { background-color: #4DB64D; }"
        "QPushButton:pressed { background-color: #2E7C2E; }"
        );

    QFont titleFont = titleLabel->font();
    titleFont.setPointSize(48);
    titleFont.setBold(true);
    titleLabel->setFont(titleFont);
    titleLabel->setStyleSheet("color: #66FF66; margin-bottom: 20px;");

    QFont infoFont = levelInfoLabel->font();
    infoFont.setPointSize(20);
    levelInfoLabel->setFont(infoFont);
    scoreInfoLabel->setFont(infoFont);
}

void WinMenu::setLevelCompleted(const QString &levelName, int score)
{
    levelInfoLabel->setText(QString("You completed %1!").arg(levelName));
    if (score >= 0) {
        scoreInfoLabel->setText(QString("Score: %1").arg(score));
        scoreInfoLabel->setVisible(true);
    } else {
        scoreInfoLabel->setVisible(false);
    }
}

void WinMenu::NextLvl()
{
    emit nextLevelRequested();
}

void WinMenu::GoToUprgade()
{
    emit upgradeMenuRequested();
}

void WinMenu::Quit()
{
    emit quitToMainMenuRequested();
}
