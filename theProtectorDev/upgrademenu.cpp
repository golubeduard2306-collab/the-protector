#include "upgrademenu.h" // Contient la déclaration de UpgradeNodeButton

#include "upgradeship.h"       // Inclut la définition complète de UpgradeShip
#include "uprgademachinegun.h" // Inclut la définition complète de UpgradeMachineGun (utilise ton nom de fichier exact)

#include <QDebug>
#include <QPixmap>
#include <QPalette>
#include <QFont>
#include <QStyle>        // Pour style()->unpolish/polish
#include <QApplication>  // Optionnel

// --- IMPLÉMENTATION DE UpgradeNodeButton ---
UpgradeNodeButton::UpgradeNodeButton(const QString &text, QWidget *parent)
    //: QPushButton(text.replace(" ", "\n"), parent)
{
    applyStyle();
    this->setProperty("purchased", false);
}

UpgradeNodeButton::UpgradeNodeButton(QWidget *parent)
    : QPushButton(parent)
{
    applyStyle();
    this->setProperty("purchased", false);
}

void UpgradeNodeButton::applyStyle() {
    this->setFixedSize(80, 80);
    this->setStyleSheet(
        "UpgradeNodeButton {"
        "   border: 2px solid #FFFFFF;"
        "   border-radius: 40px;"
        "   background-color: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #505050, stop:1 #303030);"
        "   color: white;"
        "   font-size: 9px;"
        "   padding: 5px;"
        "   text-align: center;"
        "}"
        "UpgradeNodeButton:hover {"
        "   background-color: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #606060, stop:1 #404040);"
        "}"
        "UpgradeNodeButton:pressed {"
        "   background-color: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #404040, stop:1 #202020);"
        "}"
        "UpgradeNodeButton[purchased=\"true\"] {"
        "   background-color: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #008000, stop:1 #004000);"
        "   border: 2px solid #A0FFA0;"
        "}"
        );
}

void UpgradeNodeButton::setPurchased(bool purchased) {
    this->setProperty("purchased", purchased);
    if (style()) {
        style()->unpolish(this);
        style()->polish(this);
    }
    update();
}
// --- FIN IMPLÉMENTATION UpgradeNodeButton ---

// --- Implémentation de UpgradeMenu ---
UpgradeMenu::UpgradeMenu(QWidget *parent)
    : QWidget(parent), // Initialisation des membres dans la liste d'initialisation
    titleLabel(new QLabel("UPGRADE STATION", this)),
    backButton(new QPushButton("Back", this)),
    resetButton(new QPushButton("Reset", this)),
    mainLayout(new QVBoxLayout(this)), // 'this' comme parent, s'appliquera automatiquement
    headerLayout(nullptr), // Sera créé dans setupUi
    navigationLayout(nullptr), // Sera créé dans setupUi
    navigateToShipButton(nullptr), // Sera créé dans setupUi
    navigateToMachineGunButton(nullptr), // Sera créé dans setupUi
    pagesStackedWidget(nullptr), // Sera créé dans setupUi
    upgradeShipPage(nullptr), // Sera créé dans setupUi
    upgradeMachineGunPage(nullptr) // Sera créé dans setupUi
{
    setFixedSize(960, 540);
    setAutoFillBackground(true);

    setBackground();
    setupUi();
    // setLayout(mainLayout); // Plus besoin si mainLayout a `this` comme parent dans sa création
}

UpgradeMenu::~UpgradeMenu() {
    // Les widgets enfants sont automatiquement supprimés par Qt.
    // Pas besoin de delete explicite pour les pointeurs de widgets initialisés avec `this` ou ajoutés à des layouts gérés par `this`.
}

void UpgradeMenu::setBackground() {
    QString backgroundImagePath = ":/images/images/backUpgradeMenu";
    QPixmap backgroundPixmap(backgroundImagePath);
    if (backgroundPixmap.isNull()) {
        qWarning() << "ERREUR: L'image de fond de l'UpgradeMenu n'a pas pu être chargée:" << backgroundImagePath;
        QPalette palette;
        palette.setColor(QPalette::Window, QColor("#2c3e50"));
        setPalette(palette);
    } else {
        QSize windowSize = size();
        QPixmap scaledPixmap = backgroundPixmap.scaled(windowSize, Qt::KeepAspectRatioByExpanding, Qt::SmoothTransformation);
        if (scaledPixmap.width() > windowSize.width() || scaledPixmap.height() > windowSize.height()) {
            int x = (scaledPixmap.width() - windowSize.width()) / 2;
            int y = (scaledPixmap.height() - windowSize.height()) / 2;
            scaledPixmap = scaledPixmap.copy(x, y, windowSize.width(), windowSize.height());
        }
        QPalette palette;
        palette.setBrush(QPalette::Window, scaledPixmap);
        setPalette(palette);
    }
}

void UpgradeMenu::setupUi() {
    headerLayout = new QHBoxLayout();
    backButton->setStyleSheet("QPushButton { font-size: 11pt; padding: 8px; color:white; background-color: #c62828; border-radius: 4px;} QPushButton:hover{background-color:#e53935;} QPushButton:pressed{background-color:#b71c1c;}");
    resetButton->setStyleSheet("QPushButton { font-size: 11pt; padding: 8px; color:white; background-color: #ff8f00; border-radius: 4px;} QPushButton:hover{background-color:#ffa000;} QPushButton:pressed{background-color:#ef6c00;}");
    headerLayout->addWidget(backButton, 0, Qt::AlignLeft);
    headerLayout->addStretch();
    titleLabel->setFont(QFont("Arial", 32, QFont::Bold));
    titleLabel->setStyleSheet("color: white; background-color: transparent; qproperty-alignment: AlignCenter;");
    headerLayout->addWidget(titleLabel);
    headerLayout->addStretch();
    headerLayout->addWidget(resetButton, 0, Qt::AlignRight);
    mainLayout->addLayout(headerLayout);

    navigationLayout = new QHBoxLayout();
    navigationLayout->setSpacing(20);
    navigationLayout->setAlignment(Qt::AlignCenter);
    mainLayout->addSpacing(15);

    navigateToShipButton = new QPushButton("Améliorations Vaisseau", this);
    navigateToMachineGunButton = new QPushButton("Améliorations Mitrailleuse", this);

    QString navButtonStyle_common = "font-size: 14pt; padding: 12px 25px; color:white; border-radius:5px; border: 1px solid #757575;";
    QString navButtonStyle_inactive_base = "background-color: #424242;";
    QString navButtonStyle_hover = "QPushButton:hover{background-color:#616161;}";

    navigateToShipButton->setStyleSheet(navButtonStyle_common + navButtonStyle_inactive_base + navButtonStyle_hover);
    navigateToMachineGunButton->setStyleSheet(navButtonStyle_common + navButtonStyle_inactive_base + navButtonStyle_hover);

    navigationLayout->addStretch();
    navigationLayout->addWidget(navigateToShipButton);
    navigationLayout->addWidget(navigateToMachineGunButton);
    navigationLayout->addStretch();
    mainLayout->addLayout(navigationLayout);
    mainLayout->addSpacing(15);

    pagesStackedWidget = new QStackedWidget(this);
    pagesStackedWidget->setStyleSheet("background-color: transparent;");

    upgradeShipPage = new UpgradeShip(pagesStackedWidget);
    pagesStackedWidget->addWidget(upgradeShipPage);

    upgradeMachineGunPage = new UpgradeMachineGun(pagesStackedWidget);
    pagesStackedWidget->addWidget(upgradeMachineGunPage);

    mainLayout->addWidget(pagesStackedWidget, 1);

    connect(backButton, &QPushButton::clicked, this, &UpgradeMenu::onBackButtonClicked);
    connect(resetButton, &QPushButton::clicked, this, &UpgradeMenu::onResetButtonClicked);
    connect(navigateToShipButton, &QPushButton::clicked, this, &UpgradeMenu::onNavigateToShipClicked);
    connect(navigateToMachineGunButton, &QPushButton::clicked, this, &UpgradeMenu::onNavigateToMachineGunClicked);

    onNavigateToShipClicked();
}

void UpgradeMenu::onBackButtonClicked() { emit backToPreviousPage(); }
void UpgradeMenu::onResetButtonClicked() { emit upgradeReset(); }

void UpgradeMenu::onNavigateToShipClicked() {
    if (pagesStackedWidget && upgradeShipPage && navigateToShipButton && navigateToMachineGunButton) { // Vérifier tous les pointeurs
        pagesStackedWidget->setCurrentWidget(upgradeShipPage);
        QString common = "font-size: 14pt; padding: 12px 25px; color:white; border-radius:5px; border: 1px solid #757575;";
        QString inactive = "background-color: #424242;";
        QString active = "background-color: #00695c; border-color: #004d40;";
        QString hover_inactive = "QPushButton:hover{background-color:#616161;}";
        QString hover_active = "QPushButton:hover{background-color:#00796b;}";

        navigateToShipButton->setStyleSheet(common + active + hover_active);
        navigateToMachineGunButton->setStyleSheet(common + inactive + hover_inactive);
        navigateToShipButton->setEnabled(false);
        navigateToMachineGunButton->setEnabled(true);
    }
    qDebug() << "Navigation vers la page des améliorations du Vaisseau.";
}

void UpgradeMenu::onNavigateToMachineGunClicked() {
    if (pagesStackedWidget && upgradeMachineGunPage && navigateToShipButton && navigateToMachineGunButton) { // Vérifier tous les pointeurs
        pagesStackedWidget->setCurrentWidget(upgradeMachineGunPage);
        QString common = "font-size: 14pt; padding: 12px 25px; color:white; border-radius:5px; border: 1px solid #757575;";
        QString inactive = "background-color: #424242;";
        QString active = "background-color: #00695c; border-color: #004d40;";
        QString hover_inactive = "QPushButton:hover{background-color:#616161;}";
        QString hover_active = "QPushButton:hover{background-color:#00796b;}";

        navigateToShipButton->setStyleSheet(common + inactive + hover_inactive);
        navigateToMachineGunButton->setStyleSheet(common + active + hover_active);
        navigateToShipButton->setEnabled(true);
        navigateToMachineGunButton->setEnabled(false);
    }
    qDebug() << "Navigation vers la page des améliorations de la Mitrailleuse.";
}
