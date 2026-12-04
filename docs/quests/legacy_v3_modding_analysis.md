# Analyse du modding historique `old_version/V3`

## Objectif
Cette note décrit la façon dont le modding `V3` a été construit, pour aider Codex a :

- reconnaitre les conventions historiques,
- ne pas "corriger" a tort des patterns volontaires,
- réutiliser ce qui marche,
- éviter de reproduire les parties les plus fragiles.

Le dossier analyse est :

- `old_version/V3/PROGRAM/`
- `old_version/V3/RESOURCE/`

## 1. Signature générale du modding V3

Le modding `V3` suit une logique très concrète :

- `PJ_` sert de préfixe personnel ou de marqueur de surcouche.
- `S1`, `S2`, `M1` servent de familles de quêtes.
- `quest_...` sert souvent aux handlers runtime et aux transitions.

En pratique, on voit trois couches de nommage superposées :

- nom de journal ou texte visible : `PJ_S1`, `PJ_S2`, `PJ_M1`
- état joueur : `pchar.quest_S1_*`, `pchar.quest_S2_*`, `pchar.quest_M1_*`
- handlers d'événement : `quest_S1_*`, `quest_S2_*`, `quest_M1_*`

Ce n'est pas homogène, mais ce n'est pas arbitraire : la logique distingue en fait

- l'auteur ou l'outil (`PJ_`),
- la famille de quête (`S1/S2/M1`),
- le mécanisme runtime (`quest_*`).

## 2. Les trois grandes familles de quêtes

### `S1`: chasse au trésor multi-îles
Le coeur est initialise dans :

- `old_version/V3/PROGRAM/QUESTS/quests_reaction.c`

Points structurants :

- `GenerateTreasureHunterQuests()` initialise le catalogue et les états.
- `TreasureHunterNextStep()` branche les étapes et les `win_condition`.
- le journal est porte par `#QUEST PJ_S1` dans `old_version/V3/RESOURCE/INI/TEXTS/FRENCH/QUESTBOOK/quests_texts.txt`.

Pattern dominant :

- un PNJ temporaire par île,
- un dialogue quasi identique par île,
- une progression par étapes,
- un final base sur une zone de coordonnées via `locator_PJ`.

### `S2`: quête des amoureux
Le coeur repose sur :

- PNJ temporaires dans `old_version/V3/PROGRAM/Characters/French/init/TempQuestCharacters.c`
- dialogues `PJ Quest S2 amant_dialog.c`, `PJ Quest S2 smjh_dialog.c`, `PJ Quest S2 Fabiola Rochefort_dialog.c`
- journal `#QUEST PJ_S2`

Pattern dominant :

- même schéma de quête rejoue sur plusieurs villes,
- même duo "amant + future fiancée",
- meilleure mutualisation que `S1`, car une partie du dialogue se paramètre par `pchar.location`.

`S2` montre la forme la plus factorisée de ton ancien modding.

### `M1`: quête moyenne scenario/conquete
Le coeur repose sur :

- `PJ Quest M1 Francois l_Olonnais_dialog.c`
- `PJ Quest M1 Chui A-poo_dialog.c`
- nombreuses transitions dans `old_version/V3/PROGRAM/QUESTS/quests_reaction.c`
- journal `#QUEST PJ_M1`

Pattern dominant :

- quête plus scriptée,
- plus de mise en scène,
- plus de conditions de capture de forts et d'arrivée dans les ports,
- logique plus proche d'une mini campagne que d'une quête ponctuelle.

## 3. Les fichiers vraiment centraux dans `V3`

### `old_version/V3/PROGRAM/QUESTS/quests.c`
C'est ici que tu as branche une grosse partie de la logique de présence des PNJ sur chargement de lieu.

Le point clé est `QuestsCheck_forLocEnter()`.

Ce que cette fonction fait dans `V3`:

- retire ou masque des PNJ temporaires,
- les replace selon `pchar.location`,
- applique des probabilités d'apparition,
- fait vivre `S1`, `S2` et `M1` au niveau global.

Interprétation :

- tu as transforme un hook moteur très central en "routeur d'apparition de quêtes".
- c'est efficace pour itérer vite.
- c'est puissant, mais fragile parce que global.

### `old_version/V3/PROGRAM/QUESTS/quests_reaction.c`
C'est le véritable cerveau du modding `V3`.

Il contient :

- l'initialisation de `S1`,
- les handlers `quest_S1_*`, `quest_S2_*`, `quest_M1_*`,
- le téléport de dev `PJ_QR_teleportation_1`,
- la majorité des transitions gameplay.

Interprétation :

- la logique de haut niveau est concentrée au bon endroit pour ce moteur,
- mais le fichier devient très gros,
- ce qui augmente fortement le risque d'erreur de nommage ou de collision d'état.

### `old_version/V3/PROGRAM/QUESTS/quests_check.c`
Tu y as ajoute un vrai prolongement moteur avec `locator_PJ`.

Ce point est important :

- tu n'as pas seulement "consomme" les conditions existantes,
- tu as étendu le mini langage des conditions de quête pour tes besoins.

Interprétation :

- très bon exemple des limites du moteur d'origine,
- mais aussi de l'endroit ou le code devient le plus sensible.

Comme `quests_check.c` est transversal, toute modification ici a des effets potentiels sur tout le jeu.

### `old_version/V3/PROGRAM/Characters/French/init/TempQuestCharacters.c`
Ce fichier joue le rôle d'usine a PNJ de quête.

On y voit :

- un bloc `S1`,
- un bloc `S2`,
- un bloc `M1`,
- des variantes de PNJ civils,
- des PNJ de combat,
- des PNJ utilitaires.

Interprétation :

- tu as bien identifie que les quêtes vivent aussi dans les personnages,
- mais tout étant centralise dans un seul gros fichier, la maintenance devient lourde.

### `old_version/V3/PROGRAM/DIALOGS/*.c`
Les dialogues sont une couche majeure de ton workflow.

Constat :

- `S1` duplique une même structure de dialogue par île,
- `S2` mutualise mieux,
- `M1` est beaucoup plus scénarise,
- tu relies très souvent la fin d'un noeud a `AddDialogExitQuest(...)`.

Interprétation :

- tes dialogues ne sont pas seulement du texte,
- ce sont de vrais points d'entrée de la machine a états.

## 4. Ce que ton modding fait bien

### 1. Il respecte les limites du moteur
Tu travailles avec les mécanismes vraiment disponibles :

- `PChar.quest.*`
- `AddDialogExitQuest(...)`
- `win_condition`
- repositionnement de PNJ
- quêtes a étapes
- journal de quête

Tu ne luttes pas contre le moteur, tu le pousses juste jusqu'à sa limite.

### 2. Il est pense pour itérer vite
Les PNJ utilitaires de dev confirment une méthode pragmatique :

- `PJ PNJ voyage.c` pour teleport/se replacer vite,
- `PJ PNJ Trop Fort.c` pour argent, XP, réputation.

Ça colle exactement a ta remarque :

- faire par touches,
- valider une petite tranche,
- déboguer vite,
- garder les gros dialogues possibles en une fois parce qu'ils sont plus auto-portés.

### 3. Le journal de quête est vraiement exploite
Les textes de `PJ_S1`, `PJ_S2`, `PJ_M1` ne sont pas cosmétiques.

Ils servent à :

- guider le joueur,
- compenser la faiblesse de l'UI,
- documenter des parcours parfois complexes,
- rendre jouables des quêtes a locators et a positions implicites.

### 4. `S2` montre une bonne mutualisation
`S2` prouve que tu as déjà commence a factoriser :

- un même schéma narratif,
- peu de scripts de dialogue,
- des variantes injectées par lieu.

Pour les futurs travaux, `S2` est un meilleur modele que `S1`.

## 5. Les limites et fragilités observées

### 1. Le nommage est lisible localement, mais pas globalement
Exemples de coexistence :

- `PJ_S1`
- `quest_S1_agreeded`
- `quest_S1_completed_1`
- `pchar.quest_S1_gain_jewelry16`
- `pchar.quest.quest_S1_completed_1.win_condition...`

Problème :

- on comprend l'intention a la lecture,
- mais la prédictibilité globale reste faible,
- surtout pour un agent ou un humain qui reprend le code plus tard.

### 2. `S1` explose en état
Le nombre de flags `pchar.quest_S1_*` est très grand :

- progression,
- récompenses,
- visibilité,
- échec,
- localisation,
- compteurs,
- variantes de bijoux.

Problème :

- la quête marche,
- mais le risque de faute de frappe ou d'état oublie augmente énormément.

### 3. Beaucoup de duplication dans les dialogues `S1`
Les dialogues `PJ Quest S1 *` répètent presque le même squelette :

- intro,
- acceptation,
- attente,
- validation,
- partage du trésor,
- combat éventuel.

Problème :

- une correction doit être dupliquée partout,
- toute divergence devient vite involontaire,
- le debug devient plus long.

### 4. Le moteur est étendu de manière très ciblée
Le `locator_PJ` dans `quests_check.c` est puissant, mais ultra lie a `S1`.

Problème :

- la surcouche n'est pas générique,
- elle embarque de la logique de gameplay dans une couche moteur,
- elle devient difficile a réutiliser proprement pour autre chose.

### 5. `quests.c` devient une zone a très fort couplage
Le reroutage de PNJ dans `QuestsCheck_forLocEnter()` est pratique, mais dangereux.

Problème :

- beaucoup d'effets de bord,
- dépendance forte au lieu courant,
- sensibles aux reloads,
- sensibles aux IDs exacts de locations.

## 6. Lecture de ta méthode de développement

Ton modding raconte une méthode claire :

### Tu prototypais par boucle courte
- ajouter un PNJ ou une condition,
- tester tout de suite,
- te téléporter si besoin,
- te donner des ressources si besoin,
- corriger la tranche avant de continuer.

### Tu gardais les dialogues comme "blocs cohérents"
Les dialogues peuvent être écrits en une fois parce que :

- ils ont une frontière claire,
- ils sont faciles a relire seuls,
- leur branchement sur le runtime est visible via `AddDialogExitQuest(...)`.

### Tu acceptais le code transitoire de debug
On voit des marqueurs du style :

- `PJ DEBUG TEST`
- `1 == 1`
- `a supprimer`
- commentaires de création de quête

Ce n'est pas "propre", mais ça montre un processus de dev concret et efficace pour un moteur aussi vieux.

## 7. Ce qu'il faut retenir pour les futurs travaux

### A conserver
- le travail par petites touches,
- les PNJ/outils de dev hors logique principale,
- le journal de quête riche,
- les quêtes ancrées dans des lieux existants,
- la mutualisation partielle a la `S2`.

### A améliorer
- un schéma de nommage plus stable,
- moins de duplication de dialogues,
- moins de logique quest-specific dans `quests_check.c`,
- moins d'apparitions gérées a la main dans `quests.c`,
- plus de helpers réutilisables pour les récompenses et les transitions.

## 8. Convention pratique pour la reprise

Quand Codex croisera un identifiant `V3`, il devra le lire ainsi :

- `PJ_*`: marqueur historique perso ou utilitaire
- `PJ_S1`, `PJ_S2`, `PJ_M1`: familles de quête visibles/journal
- `quest_S1_*`, `quest_S2_*`, `quest_M1_*`: handlers runtime
- `pchar.quest_S1_*`, `pchar.quest_S2_*`, `pchar.quest_M1_*`: état de progression

Autrement dit :

- le nommage n'est pas proprement normalise,
- mais il est suffisamment structure pour être exploitable,
- a condition de le lire comme une convention historique et non comme un schéma moderne.