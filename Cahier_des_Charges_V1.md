# Cahier des Charges – The protector

* **Nom du Document :** Cahier des charges - The Protector
* **Auteur/Concepteur Principal :** Eduard Golub, Noah Paulmier, Ismaël Martino, Bastien Poissonnet
* **Date de Création :** Mai 2025
* **Version :** 1.2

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
8.  Système Économique et Améliorations (Roguelite)
9.  Direction Artistique et Style Visuel
10. Conception Audio
11. Système de Sauvegarde
12. ajout de mods

---

## 1. Introduction et Concept Général

* **Titre :** The Protector
* **Concept :** Jeu de tir spatial (shoot'em up) en 2D au style visuel épuré rappelant les jeux Flash. Le joueur pilote un vaisseau spatial vulnérable (détruit en un coup) et doit survivre à des vagues d'astéroïdes de plus en plus dangereuses et affronter des boss imposants. Le jeu adopte une structure de type roguelite : chaque partie est une nouvelle tentative, avec des améliorations acquises via un système de "pierres" (monnaie) qui ne persistent que pour la durée de la session en cours. L'objectif principal est d'atteindre le score le plus élevé et de progresser le plus loin possible.

## 2. Présentation de l'équipe

**L'ÉQUIPE AU COMPLET - PASSIONNÉE DE JEUX VIDÉO**

### PRÉSENTATION
Nous sommes une équipe de quatre développeurs unis par une passion commune pour la création de jeux vidéo. Avec "The Protector", nous mettons notre enthousiasme et nos compétences au service d'une expérience de jeu fun et addictive.

### JEU TERMINÉ À 100% (Exemples de jeux appréciés/maîtrisés)
* **Eduard :** Cult of The Lamb
* **Noah :** Dark Souls 3
* **Bastien :** Cyberpunk 2077
* **Ismaël :** Spiderman 2 (2024)

## 3. Éléments Narratifs

* **Histoire**
    * Nous sommes en 2050, depuis quelque années, La Terre n'est plus la seule planete connu ayant de la vie intelligente sur son sol, une autre à été trouvée. Cependant, cette présence est loin d'être pacifique et ne souhaite pas partager ses connaissances mais nous dominer ! C'est aujourd'hui que les aliens ont décidé d'attaquer mais nous sommes prêt, l'armée a créée un vaisseau capable de contrer l'attaque de nos hostiles voyageur, il ne manque plus qu'un pilote... Et c'est vous l'élu qui à été choisi pour défendre notre planete bleue, c'est vous la personne qui offrira la libertée aux humains, c'est vous le dernier espoir de l'humanitée.
* **Types de Cinématiques :**
    * **Introduction :** Courte cinématique au lancement du jeu pour planter le décor.
    * **Apparition de Boss :** Très courtes séquences d'introduction pour chaque boss (optionnel, peut être intégré directement au gameplay).
    * **Destruction de Boss :** Courtes séquences pour marquer la victoire contre un boss.

## 4. Interface/Menu

* **Menu de démarrage**
    * Nom du jeu en grand.
    * Arrière-plan.
    * Trois boutons (Jouer, Options, Quitter).
    * **Jouer**
        * Choix de la sauvegarde, possibilité de créer une nouvelle sauvegarde.
    * **Options**
        * Possibilité de modifier le niveau sonore.
    * **Quitter**
        * Quitte le jeu.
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
* **Écran de mort**
    * Niveau affiché en haut à droite.
    * Affichage "You Lose".
    * Affichage du score fait / score nécessaire pour passer le niveau.
    * Affichage "You need X points to unlock the next lvl".
    * Affichage nom du monde et niveau.
    * Arrière-plan flouté.
    * Trois boutons (Level Choice, Try Again, Upgrade).

## 5. Mécaniques de Jeu Principales (Gameplay Loop)

* **Contrôles du Vaisseau :**
    * Déplacement horizontal dans un écran fixe.
    * Tir : Cadence de tir de base, projectiles illimités.
* **Objectif Principal par Niveau Standard :** Atteindre un score cible défini pour accéder au niveau suivant ou à un boss.
* **Condition de Défaite :** Le vaisseau du joueur est détruit par le moindre contact avec un astéroïde, un projectile ennemi, ou certaines attaques de boss.

## 6. Système de Progression et Difficulté

* **Progression Inter-Niveaux :** Atteinte d'un score seuil.
* **Difficulté Croissante :**
    * Augmentation progressive des points de vie des astéroïdes au fil des niveaux.
    * Augmentation du nombre d'astéroïdes apparaissant simultanément ou en vagues successives.
    * Potentiellement, apparition de nouveaux types d'astéroïdes (astéroïdes sans indication de vie).

## 7. Personnages et Entités

### 7.1 Vaisseau du Joueur
* **Design :** Simple, reconnaissable, avec des indicateurs visuels clairs pour les améliorations (canons supplémentaires, bouclier).
* **Capacités de Base :** Mouvement, tir simple.
* **Vulnérabilité :** Détruit en un coup (sauf amélioration bouclier).

### 7.2 Astéroïdes
* **Apparition :** Entrent dans l'aire de jeu depuis les bords de l'écran.
* **Comportement :** Se déplacent avec la gravité en rebondissant sur le sol, ils peuvent entrer en collision avec d'autres astéroïdes. Leur hauteur dépend de leurs points de vie. Ils ne peuvent pas sortir de l'écran.
* **Types et Fragmentation :**
    * **Taille 3 (Grande) :** En se brisant, génère 2 astéroïdes de Taille 2.
    * **Taille 2 (Moyenne) :** En se brisant, génère 2 astéroïdes de Taille 1.
    * **Taille 1 (Petite) :** Disparaît en se brisant, potentiellement en laissant des points de score.
* **Points de Vie (PV) :** Les PV des astéroïdes sont indépendants de leur taille. Un petit astéroïde peut donc être aussi, voire plus, résistant qu'un gros.
* **Dangerosité :** Tout contact avec un astéroïde, quelle que soit sa taille, est létal pour le joueur.

### 7.3 Boss
* **Généralités :**
    * La barre de vie des boss n'est jamais affichée au joueur. La progression des phases ou la défaite est indiquée par des changements visuels et sonores.
    * La défaite d'un boss permet de passer au niveau ou à la section suivante.
    * Chaque boss lâche des "pierres" d'une couleur spécifique (voir section 8).
* **Boss 1 : "Le Titan Tombeur"** (Nom provisoire)
    * **Apparence :** Imposante, mécanique ou rocheuse.
    * **Comportement :**
        1.  *Phase d'Ascension :* Monte très lentement dans l'aire de jeu.
        2.  *Apogée :* Atteint une altitude maximale, signalant l'attaque imminente.
        3.  *Chute Brutale :* Tombe rapidement et violemment sur une **zone spécifique et clairement signalée** au sol. La zone d'impact ne couvre pas toute la largeur pour permettre l'esquive.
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

## 8. Système Économique et Améliorations (Roguelite)

* **Monnaie : "Pierres"**
    * **Nature :** Ressource collectée et dépensée uniquement durant la sauvegarde en cours.
    * **Acquisition :**
        * *Niveaux Standards :* Des pierres de couleurs similaires aux astéroïdes détruits tombent au sol (la quantité dépend de la dureté de l'astéroïde détruit) et doivent être récupérées par le joueur (jaune, vert, bleu).
        * *Boss :* Chaque boss, une fois vaincu, libère une quantité significative de pierres d'une couleur qui lui est propre et unique.
* **Arbre de Compétences / Boutique d'Améliorations :**
    * **Accès :** Entre les niveaux, ou après une mort.
    * **Fonctionnement :** Le joueur dépense les pierres collectées pour acquérir des améliorations actives pour la sauvegarde en cours.
    * **Branche bleu**
        * Augmentation de la cadence de tir I (15 bleu)
        * Augmentation de la cadence de tir II (40 bleu)
        * Augmentation de la cadence de tir III (75 bleu)
        * Augmentation de la cadence de tir IV (110 bleu)
        * Augmentation de la cadence de tir V (170 bleu)
    * **Branche rouge**
        * Augmentation des dégats I (80 rouge)
        * Augmentation des dégats II (130 rouge)
        * Augmentation des dégats III (200 rouge)
    * **Branche verte**
        * Bouclier (encaisse un astéroïde taiile 1) (30 de chaque couleur)
        * Bouclier (encaisse un astéroïde taiile 2) (70 de chaque couleur)
        * Bouclier (encaisse un astéroïde taiile 3) (150 de chaque couleur)
    * **Branche grise**
        * Ajout d'un second canon. (40 de chaque couleur)
        * Ajout d'un troisième canon. (90 de chaque couleur)
        * Ajout d'un Quatrième canon. (150 de chaque couleur)
    * **Branche jaune**
        * Augmentation de la vitesse de déplacement du vaisseau I (60 jaune)
        * Augmentation de la vitesse de déplacement du vaisseau II (90 jaune)
        * Augmentation de la vitesse de déplacement du vaisseau III (115 jaune)
        * Augmentation de la vitesse de déplacement du vaisseau IV (145 jaune)
    * **Canon a équiper**
        * mitraillette 
        * sniper (1 or)
        * laser orbital (1 or)
        * lance flamme (1 or)

## 9. Direction Artistique et Style Visuel

* **Esthétique Générale :** Inspirée des jeux Flash : simple, claire, avec des formes vectorielles ou du pixel art épuré. L'accent est mis sur la lisibilité de l'action.
* **Couleurs :** Palette de couleurs contrastées pour bien distinguer le joueur, les ennemis, les projectiles et les collectibles. Les couleurs des pierres doivent être distinctes.
* **Effets Visuels :**
    * Tirs, impacts, explosions d'astéroïdes et de vaisseau.
    * Effets spécifiques pour les attaques de boss (rayon laser, chute du Boss 1, projectiles du Boss 2).
    * Feedback visuel pour la collecte de pierres et l'activation d'améliorations.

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

## 11. Système de Sauvegarde

* **Système de Sauvegarde :** La progression (score, améliorations) est sauvegardée à chaque nouvelle partie. Le joueur peut créer une nouvelle sauvegarde ou en commencer une nouvelle. Il peut aussi sauvegarder des sauvegardes deja éxigente.

## 12. Ajout de mods

* **mode infini :** un mode ou le joueur peut jouer a l'infini avec des astéroïde qui arrivent en continue
* **mode duo :** mode deux joueurs avec deux caisseaux
