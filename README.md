# Cahier des Charges – The Protector

* **Nom du Document :** Cahier des charges - The Protector
* **Auteur/Concepteur Principal :** Eduard Golub, Noah Paulmier, Ismaël Martino, Bastien Poissonnet
* **Date de Création :** Mai 2025
* **Version :** 3

---

## Table des Matières
1.  Introduction et Concept Général
2.  Présentation de l'équipe
3.  Éléments Narratifs
4.  Mécaniques de Jeu Principales
5.  Interface/Menu
6.  Système de Progression et Difficulté
7.  Personnages et Entités
    * 7.1 Vaisseau du Joueur
    * 7.2 Astéroïdes
    * 7.3 Boss
8.  Système Économique et Améliorations
9.  Direction Artistique et Style Visuel
10. Conception Audio
11. Système de Sauvegarde
12. Ajout de modes
13. Déroulement des niveaux
14. Versions attendues
15. Options

---

## 1. Introduction et Concept Général

* **Titre :** The Protector
* **Concept :** Jeu de tir spatial (shoot'em up) en 2D au style visuel épuré rappelant les jeux Flash. Le joueur pilote un vaisseau spatial vulnérable (détruit en un coup) et doit survivre à des vagues d'astéroïdes de plus en plus dangereuses et affronter des boss imposants. Le jeu adopte une structure de type roguelite : chaque partie est une nouvelle tentative, avec des améliorations acquises via un système de "pierres" (monnaie). L'objectif principal est d'atteindre le score le plus élevé et de progresser le plus loin possible.

***

## 2. Présentation de l'équipe

**L'ÉQUIPE AU COMPLET - PASSIONNÉE DE JEUX VIDÉO**

### PRÉSENTATION
Nous sommes une équipe de quatre développeurs unis par une passion commune pour la création de jeux vidéo. Avec "The Protector", nous mettons notre enthousiasme et nos compétences au service d'une expérience de jeu fun et addictive.

### JEU TERMINÉ À 100% (Exemples de jeux appréciés/maîtrisés)
* **Eduard :** Cult of The Lamb
* **Noah :** Dark Souls 3
* **Bastien :** Cyberpunk 2077
* **Ismaël :** Spiderman 2 (2024)

***

## 3. Éléments Narratifs

* **Histoire**
    * Nous sommes en 2050. Depuis quelques années, la Terre n'est plus la seule planète connue ayant de la vie intelligente sur son sol ; une autre a été trouvée. Cependant, cette présence est loin d'être pacifique et ne souhaite pas partager ses connaissances, mais nous dominer ! C'est aujourd'hui que les aliens ont décidé d'attaquer, mais nous sommes prêts. L'armée a créé un vaisseau capable de contrer l'attaque de nos hostiles voyageurs. Il ne manque plus qu'un pilote... Et c'est vous l'élu qui a été choisi pour défendre notre planète bleue, c'est vous la personne qui offrira la liberté aux humains, c'est vous le dernier espoir de l'humanité.
* **Types de Cinématiques :**
    * **Introduction :** Courte cinématique au lancement du jeu pour planter le décor.
    * **Apparition de Boss :** Très courtes séquences d'introduction pour chaque boss (optionnel, peut être intégré directement au gameplay).
    * **Destruction de Boss :** Courtes séquences pour marquer la victoire contre un boss.

***

## 4. Interface/Menu

* **Menu de démarrage**
    * Nom du jeu en grand.
    * Arrière-plan.
    * Trois boutons (Jouer, Options, Quitter).
    * **Jouer**
        * Choix du mode.
    * **Options**
        * Possibilité de modifier le niveau sonore.
    * **Quitter**
        * Quitte le jeu.
* **Choix du mode**
    * Après avoir sélectionné "Jouer".
    * Le joueur a le choix entre trois modes :
    * **Histoire**
    * **Infini**
    * **Multijoueur**
* **Choix de la sauvegarde**
    * Le joueur a le choix entre 3 emplacements de sauvegardes.
    * Si le joueur veut créer une nouvelle sauvegarde, il peut cliquer sur un emplacement de sauvegarde vide.
* **Sélection de niveau**
    * Sélection du monde.
    * Après sélection du monde, sélection du niveau (5 niveaux par monde).
    * Bouton pour revenir en arrière.
* **Arbre de compétences**
    * L'arbre de compétences doit être accessible partout à partir de l'entrée dans la sauvegarde (sauf en jeu).
    * 3 branches d'arbre (nombre de branches à définir en fonction de l'avancée).
    * Bouton pour revenir en arrière.
* **Jeu**
    * Score affiché en haut de l'écran.
    * Niveau affiché en haut à droite (ex: 1-1).
    * Vaisseau sur la partie inférieure de l'écran.
    * Décors en arrière-plan.
* **Écran de mort : mode histoire**
    * Niveau affiché en haut à droite.
    * Affichage "You Lose".
    * Affichage du score fait / score nécessaire pour passer le niveau.
    * Affichage "You need X points to unlock the next lvl".
    * Affichage nom du monde et niveau.
    * Arrière-plan flouté.
    * Trois boutons (Level Choice, Try Again, Upgrade).
* **Écran de mort : mode infini et duo**
    * afficher "you lose"
    * afficher le score effectuer
    * un champ pour pouvoir rentrer le nom du joueur
    * bouton pour aller au menu
    * bouton pour quitter
    * bouton pour recommencer
* **Pause**
    * un bouton pour sauvegarder
    * un bouton pour sauvegarder et quitter
    * un bouton pour retourner au jeu

* **Menu principal**
![menu principal](images/menu.png "Menu principal")
* **Choix du mode**
![choix du mode](images/choix_mode.png "Choix du mode")
* **Choix de la sauvegarde (vide)**
![choix de la sauvegarde vide](images/choix_sauvegarde_vide.png "Choix de la sauvegarde vide")
* **Choix de la sauvegarde (remplie)**
![choix de la sauvegarde remplie](images/choix_sauvegarde_plein.png "Choix de la sauvegarde remplie")
* **Choix du monde**
![choix du monde](images/choix_monde.png "Choix du monde")
* **Choix du niveau**
![choix du niveau](images/choix_niveaux.png "Choix du niveau")
* **écran de pause**
![choix du mode](images/pause.png "Choix du mode")
* **Choix de mort mode histoire**
![choix du mode](images/ecran_defaite.png "Choix du mode")
* **Choix de mort mode infini/duo**
![choix du mode](images/ecran_mort_infini.png "Choix du mode")

***

## 5. Mécaniques de Jeu Principales (Gameplay Loop)

* **Contrôles du Vaisseau :**
    * Déplacement horizontal dans un écran fixe.
    * Tir : Cadence de tir de base, projectiles illimités.
* **Objectif Principal par Niveau Standard :** Atteindre un score cible défini pour accéder au niveau suivant ou à un boss.
* **Condition de Défaite :** Le vaisseau du joueur est détruit par le moindre contact avec un astéroïde, un projectile ennemi, ou certaines attaques de boss.

***

## 6. Système de Progression et Difficulté

* **Progression Inter-Niveaux :** Atteinte d'un score seuil/détruire toutes les météorites.
* **Difficulté Croissante :**
    * Augmentation progressive des points de vie des astéroïdes au fil des niveaux.
    * Augmentation du nombre d'astéroïdes apparaissant simultanément ou en vagues successives.
    * Potentiellement, apparition de nouveaux types d'astéroïdes (astéroïdes sans indication de vie).

***

## 7. Personnages et Entités

### 7.1 Vaisseau du Joueur
* **Design :** Simple, reconnaissable, avec des indicateurs visuels clairs pour les améliorations (canons supplémentaires, bouclier).
* **Capacités de Base :** Mouvement, tir simple.
* **Vulnérabilité :** Détruit en un coup (sauf amélioration bouclier).

### 7.2 Astéroïdes
* **Apparition :** Entrent dans l'aire de jeu depuis les bords de l'écran dans un ordre aléatoire.
* **Comportement :** Se déplacent avec la gravité en rebondissant sur le sol, ils peuvent entrer en collision avec d'autres astéroïdes. Leur hauteur dépend de leurs points de vie (a une hauteur maximum de 90% de l'écran et a une hauteur minimum de 30% de l'écran). On applique la gravité sur tous les astéroïdes. Ils ne peuvent pas sortir de l'écran. Quand un astéroïde de taille > 1 se brise il se sépare en deux aurtes astéroïdes qui se disperce l'un a droite, l'autre a gauche.
* **Types et Fragmentation :**
    * **Taille 3 (Grande) :** En se brisant, génère 2 astéroïdes de Taille 2.
    * **Taille 2 (Moyenne) :** En se brisant, génère 2 astéroïdes de Taille 1.
    * **Taille 1 (Petite) :** Disparaît en se brisant, potentiellement en laissant des points de score.
* **Points de Vie (PV) :** Les PV des astéroïdes sont indépendants de leur taille. Un petit astéroïde peut donc être aussi, voire plus, résistant qu'un gros.
* **Dangerosité :** Tout contact avec un astéroïde, quelle que soit sa taille, est létal pour le joueur.

* **Vue du jeu**
![vue du jeu](images/jeu.png "Vue du jeu")

### 7.3 Boss
* **Généralités :**
    * La barre de vie des boss n'est jamais affichée au joueur. La progression des phases ou la défaite est indiquée par des changements visuels et sonores.
    * La défaite d'un boss permet de passer au niveau ou à la section suivante.
    * Chaque boss lâche une "pierre" d'une couleur spécifiques (une seul fois par boss)(voir section 8).
* **Boss 1 : "Le Titan Tombeur"** (Nom provisoire)
    * **Apparence :** Imposante, mécanique ou rocheuse.
    * **Comportement :**
        1.  *Phase d'Ascension :* Monte très lentement dans l'aire de jeu.
        2.  *Apogée :* Atteint une altitude maximale, signalant l'attaque imminente.
        3.  *Chute Brutale :* Tombe rapidement et violemment sur une **zone spécifiques et clairement signalée** au sol. La zone d'impact ne couvre pas toute la largeur pour permettre l'esquive.
        4.  *Effet d'Impact :* Si le joueur est touché par l'onde de choc ou l'impact direct, il est étourdi (ne peut plus se déplacer ni tirer) pendant une courte durée.
* **Boss 2 : "Le Bombardeur Aérien"**
    * **Apparence :** Vaisseau ou créature volante.
    * **Comportement :**
        1.  *Positionnement :* Reste en haut de l'écran.
        2.  *Mouvement :* Se déplace horizontalement sur toute la largeur ou une partie de l'écran.
        3.  *Attaque :* Lâche périodiquement des astéroïdes vers le bas, selon des patterns spécifiques (ex: rafales, tirs espacés, tirs ciblés).
* **Boss 3 : "Le Vaisseau Amiral Alien"**
    * **Apparence :** Grand vaisseau spatial d'origine inconnue, potentiellement avec des points faibles visibles.
    * **Comportement :**
        1.  *Attaque Principale :* Se charge visiblement pour émettre un énorme rayon laser (vertical, traversant une grande partie de l'écran).
        2.  *Phases Multiples :* À définir.

* **Vue du dernier boss**
![vue du dernier boss](images/boss.png "Vue du dernier boss")

***

## 8. Système Économique et Améliorations

* **Monnaie : "Pierres"**
    * **Nature :** Ressource collectée et dépensée uniquement durant la sauvegarde en cours.
    * **Acquisition :**
        * *Niveaux Standards :* Des pierres de couleurs similaires aux astéroïdes détruits tombent au sol (la quantité dépend de la dureté de l'astéroïde détruit) et doivent être récupérées par le joueur (jaune, vert, bleu).
        * *Boss :* Chaque boss, une fois vaincu, libère une quantité significative de pierres d'une couleur qui lui est propre et unique.

* **Arbres de compétences**
    * **Accès :** Entre les niveaux, ou après une mort.
    * **Fonctionnement :** Le joueur dépense les pierres collectées pour acquérir des améliorations actives pour la sauvegarde en cours.
    * **Vaisseau**
        * **Branche verte**
            * Bouclier (encaisse un astéroïde taille 1) (30 de chaque couleur)
            * Bouclier (encaisse un astéroïde taille 2) (70 de chaque couleur)
            * Bouclier (encaisse un astéroïde taille 3) (150 de chaque couleur)
        * **Branche jaune**
            * Augmentation de la vitesse de déplacement du vaisseau I (60 jaune)
            * Augmentation de la vitesse de déplacement du vaisseau II (90 jaune)
            * Augmentation de la vitesse de déplacement du vaisseau III (115 jaune)
            * Augmentation de la vitesse de déplacement du vaisseau IV (145 jaune)
    * **Mitraillette**
        * **Description**
            * Arme de base du jeu, qui tire des missiles automatiquement en continue.
        * **Branche bleue**
            * Augmentation de la cadence de tir I (15 bleu)
            * Augmentation de la cadence de tir II (40 bleu)
            * Augmentation de la cadence de tir III (75 bleu)
            * Augmentation de la cadence de tir IV (110 bleu)
            * Augmentation de la cadence de tir V (170 bleu)
        * **Branche rouge**
            * Augmentation des dégâts I (80 rouge)
            * Augmentation des dégâts II (130 rouge)
            * Augmentation des dégâts III (200 rouge)
        * **Branche grise**
            * Ajout d'un second canon (40 de chaque couleur)
            * Ajout d'un troisième canon (90 de chaque couleur)
            * Ajout d'un quatrième canon (150 de chaque couleur)
    * **Sniper (1 or)**
        * **Description**
            * Arme avec une faible cadence de tir, les degats de base sont assez élevé, plus la cible est loin du vaisseau plus les dégats sont grands
        * **Branche bleue**
            * Augmentation de la cadence de tir I (15 bleu)
            * Augmentation de la cadence de tir II (40 bleu)
            * Augmentation de la cadence de tir III (75 bleu)
            * Augmentation de la cadence de tir IV (110 bleu)
            * Augmentation de la cadence de tir V (170 bleu)
        * **Branche rouge**
            * Augmentation des dégâts en fonction de la distance I (80 rouge)
            * Augmentation des dégâts en fonction de la distance II (130 rouge)
            * Augmentation des dégâts en fonction de la distance III (200 rouge)
        * **Branche grise**
            * Ajout d'un second canon (40 de chaque couleur)
            * Ajout d'un troisième canon (90 de chaque couleur)
    * **Laser orbital (1 or)**
        * **Description**
            * arme qui tire un laser qui tire en continue, l'arme peut surchauffer si elle tire trop longtemps sans interuption.
        * **Branche bleue**
            * Diminution de la surchauffe I (15 bleu)
            * Diminution de la surchauffe II (40 bleu)
            * Diminution de la surchauffe III (75 bleu)
            * Diminution de la surchauffe IV (110 bleu)
        * **Branche rouge**
            * Augmentation des dégâts I (80 rouge)
            * Augmentation des dégâts II (130 rouge)
            * Augmentation des dégâts III (200 rouge)
        * **Branche grise**
            * Ajout d'un second canon (40 de chaque couleur)
            * Ajout d'un troisième canon (90 de chaque couleur)
    * **Fusil à pompe (1 or)**
        * **Description**
            * arme qui tire plusieurs balles en meme temps dans des directions diff"rentes, chaque balle ne fais pas énormément de dégats (mais si toutes les balles touches leur cibles alors les dégats seront énorme)
        * **Branche bleue**
            * Augmentation de la cadence de tir I (80 rouge)
            * Augmentation de la cadence de tir II (130 rouge)
            * Augmentation de la cadence de tir III (200 rouge)
        * **Branche rouge**
            * Augmentation des dégâts de chaque balle I (15 bleu)
            * Augmentation des dégâts de chaque balle II (40 bleu)
            * Augmentation des dégâts de chaque balle III (75 bleu)
            * Augmentation des dégâts de chaque balle IV (110 bleu)
        * **Branche grise**
            * Ajout d'un second canon (40 de chaque couleur)
            * Ajout d'un troisième canon (90 de chaque couleur)

* **Arbre vaisseau**
![arbre vaisseau](images/arbre_vaisseau.png "Arbre du vaisseau")
* **Arbre fusil à pompe**
![arbre fusil à pompe](images/arbre_pompe.png "Arbre du fusil à pompe")

***

## 9. Direction Artistique et Style Visuel

* **Esthétique Générale :** Inspirée des jeux Flash : simple, claire, avec des formes vectorielles ou du pixel art épuré. L'accent est mis sur la lisibilité de l'action.
* **Couleurs :** Palette de couleurs contrastées pour bien distinguer le joueur, les ennemis, les projectiles et les collectibles. Les couleurs des pierres doivent être distinctes.
* **Effets Visuels :**
    * Tirs, impacts, explosions d'astéroïdes et de vaisseau.
    * Effets spécifiques pour les attaques de boss (rayon laser, chute du Boss 1, projectiles du Boss 2).
    * Feedback visuel pour la collecte de pierres et l'activation d'améliorations.

***

## 10. Conception Audio (Musique et Effets Sonores)

* **Musique :**
    * Bande-son dynamique et entraînante, s'adaptant potentiellement à l'intensité de l'action (musique différente pour les niveaux standards et les combats de boss).
    * Thème principal mémorable.
* **Effets Sonores (SFX) :**
    * Tirs du vaisseau (et de ses améliorations).
    * Explosions d'astéroïdes (différenciées par taille ?).
    * Destruction du vaisseau du joueur.
    * Apparition et collecte des pierres.
    * Attaques spécifiques des boss (charge et tir du laser, impact du Boss 1, etc.).
    * Navigation dans les menus et l'arbre de compétences.
    * Alertes sonores pour les dangers imminents (ex: avant la chute du Boss 1).

***

## 11. Système de Sauvegarde

* **Système de Sauvegarde :** La progression (score, améliorations) est sauvegardée. Le joueur peut créer une nouvelle sauvegarde ou en commencer une nouvelle. Il peut aussi charger des sauvegardes déjà existantes. le joueur peut sauvegarder a tous moment depuis le menu pause accéssible partout.

***

## 12. Ajout de modes

* **Mode infini :** Un mode où le joueur peut jouer à l'infini avec des astéroïdes qui arrivent en continu. Le joueur choisit son arme au début du niveau et ne peut plus en changer. À tous les caps de 1000 points, le joueur peut améliorer une compétence.
* **Mode duo :** Mode deux joueurs avec deux vaisseaux (les mêmes règles que le mode infini).

***

## 13. Déroulement des niveaux

* **Niveau 1-1 :** Toutes les 5 secondes, envoi d'un astéroïde. Au bout de 5 vagues, envoi d'une plus grosse vague de boules. Intervalle de PV : 8-19.
* **Niveau 1-2 :** Toutes les 5 secondes, envoi d'un astéroïde. Au bout de 5 vagues, envoi d'une plus grosse vague de boules. Intervalle de PV : 11-23.
* **Niveau 1-3 :** Toutes les 5 secondes, envoi d'un astéroïde. Au bout de 5 vagues, envoi d'une plus grosse vague de boules. Intervalle de PV : 14-28.
* **Niveau 1-4 :** Toutes les 5 secondes, envoi d'un astéroïde. Au bout de 5 vagues, envoi d'une plus grosse vague de boules. Intervalle de PV : 19-34.
* **Niveau 1-5 :** Boss 1.
* **Niveau 2-1 :** Toutes les 3,5 secondes, envoi d'un astéroïde. Au bout de 4 vagues, envoi d'une plus grosse vague de boules. Intervalle de PV : 19-34.
* **Niveau 2-2 :** Toutes les 3,5 secondes, envoi d'un astéroïde. Au bout de 4 vagues, envoi d'une plus grosse vague de boules. Intervalle de PV : 22-38.
* **Niveau 2-3 :** Toutes les 3,5 secondes, envoi d'un astéroïde. Au bout de 4 vagues, envoi d'une plus grosse vague de boules. Intervalle de PV : 28-45.
* **Niveau 2-4 :** Toutes les 3,5 secondes, envoi d'un astéroïde. Au bout de 4 vagues, envoi d'une plus grosse vague de boules. Intervalle de PV : 31-50.
* **Niveau 2-5 :** Boss 2.
* **Niveau 3-1 :** Toutes les 2,5 secondes, envoi d'un astéroïde. Au bout de 3 vagues, envoi d'une plus grosse vague de boules. Intervalle de PV : 31-50.
* **Niveau 3-2 :** Toutes les 2,5 secondes, envoi d'un astéroïde. Au bout de 3 vagues, envoi d'une plus grosse vague de boules. Intervalle de PV : 39-58.
* **Niveau 3-3 :** Toutes les 2,5 secondes, envoi d'un astéroïde. Au bout de 3 vagues, envoi d'une plus grosse vague de boules. Intervalle de PV : 45-65.
* **Niveau 3-4 :** Toutes les 2,5 secondes, envoi d'un astéroïde. Au bout de 3 vagues, envoi d'une plus grosse vague de boules. Intervalle de PV : 53-100.
* **Niveau 3-5 :** Boss 3.

***

## 14. Versions attendues

* **v1**
    * Avoir le monde 1 fonctionnel, avec les menus, avec le système d'amélioration de l'arme 1, sauvegarde v1 (comprends uniquement la sauvegarde de la progression de la partie.
* **v2**
    * Système d'amélioration complet, sauvegarde v2 (comprend en plus les améliorations et les scores des modes duo et infini), mondes 2 et 3, mise en place du mode infini et multijoueur.

***

## 15. Options

* Ajout d'une manette.