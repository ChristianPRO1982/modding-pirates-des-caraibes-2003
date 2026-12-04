# Cartographie des flat files utiles au modding

## Objectif
Cette note cartographie les fichiers plats utiles au modding dans ce dépôt, en restant dans le périmètre :

- `PROGRAM/`
- `RESOURCE/`

Le focus est `quetes d'abord`, mais la carte couvre aussi les autres couches gameplay qui influencent une quête : personnages, lieux, commerce, rencontres, monde, IA, textes.

## Légende
- `Actif`: charge par le runtime ou par les scripts actifs.
- `Secondaire`: helper, fichier de validation, doc interne, ou point d'appui utile mais pas le coeur de la logique.
- `Archive/reference`: sauvegarde, variante historique, test, ou fichier hors scope gameplay texte actif.

## Vue d'ensemble
Le point d'entrée script principal est `PROGRAM/seadogs.c`. Ce fichier inclut les gros sous-systèmes et fixe l'ordre d'initialisation : nations, rencontres, canons, navires, îles, météo, interfaces, dialogues, quêtes, lieux, personnages, etc.

En pratique, une quête narrative touche le plus souvent ce faisceau :

- `PROGRAM/QUESTS/*.c`
- `PROGRAM/DIALOGS/*.c`
- `PROGRAM/DIALOGS/French/*.h`
- `PROGRAM/Characters/French/init/*.c`
- `PROGRAM/Locations/init/*.c`
- `RESOURCE/INI/TEXTS/FRENCH/QUESTBOOK/quests_texts.txt`
- `RESOURCE/INI/TEXTS/FRENCH/globals.txt`

## 1. Bootstrap et runtime global

### Actif
- `PROGRAM/seadogs.c`
  Rôle : bootstrap global, inclusions des sous-systèmes, ordre d'init, handlers globaux.
- `PROGRAM/dialog.c`
  Rôle : moteur de dialogue, chargement de `DIALOGS/*.c` et des headers de langue.
- `PROGRAM/Dialog_func.c`
  Rôle : helpers de dialogue et fonctions communes, conversion de textes globaux, utilitaires de quêtes de dialogue.
- `PROGRAM/reload.c`
  Rôle : transitions et rechargements entre mer, île, lieu.
- `PROGRAM/globals.c`
  Rôle : constantes globales et définitions utilisées partout.

### Secondaire
- `PROGRAM/CheckDlgLoad.c`
  Rôle : validation des couples `DIALOGS/*.c` + `DIALOGS/<lang>/*.h`.
- `PROGRAM/Events.h`, `PROGRAM/messages.h`
  Rôle : définitions et messages moteur.

### Archive/reference
- `PROGRAM/test.c`, `PROGRAM/test1.c`, `PROGRAM/test_seg1.c`, `PROGRAM/test_seg2.c`, `PROGRAM/memtest.c`
  Rôle : hors gameplay cible.

## 2. Quêtes

### Actif
- `PROGRAM/QUESTS/quests.c`
  Rôle : noyau des quêtes. Inclut les sous-fichiers de quête, enregistre les handlers, et dispatch les complétions.
  Point clé : `quests.c` appelle `QuestComplete()` puis `BothQuestComplete()`.
- `PROGRAM/QUESTS/quests_check.c`
  Rôle : moteur des conditions (`location`, `locator`, `Timer`, `item`, `NPC_Death`, etc.) et déclenchement des quêtes.
- `PROGRAM/QUESTS/quests_reaction.c`
  Rôle : gros bloc de réactions de quêtes et logique scénario principale.
- `PROGRAM/QUESTS/both_reaction.c`
  Rôle : réactions partagées ou transverses, souvent réutilisables par plusieurs situations.
- `PROGRAM/QUESTS/quests_movie.c`
  Rôle : séquences de quête avec fades, mise en scène, retour camera.
- `PROGRAM/QUESTS/quests_scenes.c`
  Rôle : gestion de scènes et d'enchainements scripts.
- `PROGRAM/QUESTS/characters_task.c`
  Rôle : orchestration de taches appliquées a des personnages.
- `PROGRAM/QUESTS/quests_abordage.c`
  Rôle : logique de quêtes liée a l'abordage.

### Secondaire
- `PROGRAM/QUESTS/Quest_Messages.h`
  Rôle : référence historique de messages de quête. Les textes visibles dans ce dépôt passent surtout par `globals.txt`.

### Archive/reference
- `PROGRAM/QUESTS/quests_reaction.old`
- `PROGRAM/QUESTS/both_reaction.old`
- `PROGRAM/QUESTS/quests_reaction.c.v3`
  Rôle : références historiques. A ne pas modifier pour le runtime courant.

## 3. Dialogues

### Actif
- `PROGRAM/DIALOGS/*.c`
  Rôle : logique des dialogues PNJ, souvent point d'entrée ou de progression de quête.
- `PROGRAM/DIALOGS/French/*.h`
  Rôle : tableaux `DLG_TEXT[]` liés a chaque script de dialogue.

### Comment lire le couplage
- Le script `PROGRAM/DIALOGS/blaze_dialog.c` pilote la logique.
- Le header `PROGRAM/DIALOGS/French/blaze_dialog.h` porte les lignes de texte.
- `PROGRAM/dialog.c` charge les deux couches ensemble.

### Secondaire
- `PROGRAM/DIALOGS/Quest_Generation_Functions.c`
  Rôle : utilitaires ponctuels pour generation/quetes.
- `PROGRAM/CheckDlgLoad.c`
  Rôle : vérifie la cohérence du parc de dialogues.

### Archive/reference
- Fichiers de copie ou de brouillon visibles dans `DIALOGS`, par exemple `Copy of ...`
  Rôle : a traiter avec prudence.

## 4. Personnages

### Actif
- `PROGRAM/Characters/characters.c`
  Rôle : charge les segments de personnages par langue et crée le cast.
- `PROGRAM/Characters/characters_init.c`
  Rôle : donne l'état initial du personnage principal et de variables de démarrage.
- `PROGRAM/Characters/characters.h`
  Rôle : structures et constantes liées aux personnages.
- `PROGRAM/Characters/CharacterUtilite.c`
  Rôle : utilitaires sur les personnages.
- `PROGRAM/Characters/characters_ai.c`
  Rôle : ponts entre perso et IA.
- `PROGRAM/Characters/characters_events.c`
  Rôle : évents liés aux personnages.
- `PROGRAM/Characters/characters_login.c`
  Rôle : login/logout et présence en lieu.

### Actif, très important pour les quêtes
- `PROGRAM/Characters/French/init/*.c`
  Rôle : définitions concrètes des PNJ dans la version/langue suivie par le dépôt.
  Fichiers clefs :
  - `StoryCharacters.c`
  - `TempQuestCharacters.c`
  - `TempQuestEnemy.c`
  - `Other.c`
  - fichiers par île ou catégorie (`Oxbay.c`, `Redmond.c`, `Officers.c`, `Item Traders.c`, etc.)

### Secondaire
- `PROGRAM/Characters/French/Characters_names.c`
  Rôle : noms et couches de présentation.
- `PROGRAM/Characters/Spanish/*`, `PROGRAM/Characters/German/*`
  Rôle : utile pour comprendre la structure multilingue, mais secondaire si le mod cible la branche française du dépôt.

## 5. Lieux, îles et carte du monde

### Actif
- `PROGRAM/Locations/locations.c`
  Rôle : init globale des lieux et utilitaires runtime.
- `PROGRAM/Locations/locations_init.c`
  Rôle : initialise les lieux et enchaine les fichiers par île.
- `PROGRAM/Locations/init/*.c`
  Rôle : définitions concrètes des lieux, IDs, reloads, locators, types, transitions.
  Fichiers clefs :
  - `Oxbay.c`
  - `Redmond.c`
  - `FalaiseDeFleur.c`
  - `Conceicao.c`
  - `IslaMuelle.c`
  - `Douwesen.c`
  - `QuebradasCostillas.c`
  - `KhaelRoa.c`
  - `QuestLocations.c`
  - `boarding.c`
- `PROGRAM/ISLANDS/islands.c`
  Rôle : helpers sur les îles et reloads d'île.
- `PROGRAM/ISLANDS/Islands_init.c`
  Rôle : commerce par île, points de débarquement, labels de ports/rivages, liaisons mer/terre.
- `PROGRAM/WorldMap/worldmap_init.c`
  Rôle : configuration de la carte monde et labels.
- `PROGRAM/WorldMap/worldmap.c`, `worldmap_events.c`, `worldmap_encgen.c`, `worldmap_reload.c`
  Rôle : runtime carte monde et rencontres associées.

### Secondaire
- `PROGRAM/Locations/location_init.txt`
  Rôle : doc interne précieuse sur les champs d'une location.
- `PROGRAM/Locations/locations_loader.c`
- `PROGRAM/Locations/locations_camera.c`
- `PROGRAM/Locations/locators_test.c`
  Rôle : helpers de support.

## 6. Économie, objets, navires, nations

### Actif
- `PROGRAM/STORE/initStore.c`
  Rôle : init globale des magasins.
- `PROGRAM/STORE/store_init.c`
  Rôle : associe les magasins aux iles/groupes.
- `PROGRAM/STORE/initGoods.c`
  Rôle : catalogue et stats des marchandises.
- `PROGRAM/STORE/store.h`, `goods.h`, `StoreUtilite.c`
  Rôle : définitions et support commerce.
- `PROGRAM/ITEMS/initItems.c`
  Rôle : catalogue des objets.
- `PROGRAM/ITEMS/itemLogic.c`
  Rôle : logique d'usage des objets.
- `PROGRAM/ITEMS/items_utilite.c`, `items.h`
  Rôle : support inventaire.
- `PROGRAM/Ships/Ships_init.c`
  Rôle : stats des navires, équipage, capacite, combat, prix.
- `PROGRAM/CANNONS/Cannons_init.c`
  Rôle : canons disponibles.
- `PROGRAM/NATIONS/nations_init.c`
  Rôle : nations, modelés, identités, groupes ennemis/amis de base.

### Usage quête
Ces fichiers comptent quand une quête modifie la récompense, la cargaison, le navire cible, le type d'escorte, ou les relations commerciales.

## 7. IA, rencontres et combat

### Actif
- `PROGRAM/Loc_ai/LAi_init.c`
  Rôle : noyau IA de lieu.
- `PROGRAM/Loc_ai/*.c`
  Rôle : groupes, login, sons, équipements, événements, utilitaires.
- `PROGRAM/Loc_ai/types/*.c`
  Rôle : types IA (`citizen`, `guardian`, `merchant`, `actor`, etc.).
- `PROGRAM/Loc_ai/templates/*.c`
  Rôle : comportements templates (`goto`, `follow`, `fight`, `dialog`, etc.).
- `PROGRAM/Encounters/Encounters_init.c`
  Rôle : rencontres maritimes dynamiques.
- `PROGRAM/LandEncounters/LandEnc_init.c`
  Rôle : rencontres terrestres selon type de lieu.
- `PROGRAM/SEA_AI/*.c`
  Rôle : combat naval, flotte, tirs, abordage, taches IA mer.
- `PROGRAM/BATTLE_INTERFACE/*.c`
  Rôle : interface et feedback de combat.

### Secondaire
- `PROGRAM/Loc_ai/doc/functions.txt`
- `PROGRAM/Loc_ai/doc/character_type.txt`
- `PROGRAM/Loc_ai/doc/tavern_locators.txt`
- `PROGRAM/Loc_ai/doc/sounds.txt`
- `PROGRAM/Loc_ai/doc/new_animation.txt`
- `PROGRAM/Loc_ai/doc/bugs.txt`
- `PROGRAM/Loc_ai/doc/todo.txt`
  Rôle : documentation moteur interne très utile pour coder proprement les scènes de quête.

## 8. Météo, ambiance, temporalité

### Actif
- `PROGRAM/Weather/*.c`
- `PROGRAM/Weather/Init/*.c`
  Rôle : météo, pluie, ciel, mer, soleil, variantes jour/nuit/tempete.
- `PROGRAM/calendar.c`
  Rôle : date et progression du temps.

### Usage quête
Important si une quête dépend de la nuit, d'un délai, d'un trajet carte monde, ou d'une mise en scène d'ambiance.

## 9. Textes dans RESOURCE

### Actif et dans le périmètre actuel
- `RESOURCE/INI/TEXTS/FRENCH/common.ini`
  Rôle : textes UI et noms visibles généraux.
- `RESOURCE/INI/TEXTS/FRENCH/globals.txt`
  Rôle : messages génériques, logs, rumeurs, formes d'adresse, noms globaux convertis par `GlobalStringConvert()`.
- `RESOURCE/INI/TEXTS/FRENCH/QUESTBOOK/quests_texts.txt`
  Rôle : titres et paragraphes du journal de quête, via `SetQuestHeader()` et `AddQuestRecord()`.

### Hors gameplay texte cible
- `RESOURCE/VIDEOS/French/Invasion.wmv`
  Rôle : video, pas un flat file de gameplay texte.

### Note importante
Le code ouvre aussi d'autres fichiers de langue comme `LocLables.txt`, `ItemsDescribe.txt`, `GoodsDescribe.txt`, etc., mais ils ne sont pas présents dans ce dépôt sous `RESOURCE`. Ne pas les inventer dans la cartographie courante.

## 10. Tableau rapide : objectif -> fichiers a toucher

| Objectif de modding | Fichiers a toucher en premier |
| --- | --- |
| Ajouter une quête narrative | `PROGRAM/QUESTS/quests_reaction.c`, `PROGRAM/QUESTS/both_reaction.c`, `PROGRAM/DIALOGS/*.c`, `PROGRAM/DIALOGS/French/*.h`, `RESOURCE/INI/TEXTS/FRENCH/QUESTBOOK/quests_texts.txt` |
| Ajouter un nouveau PNJ de quête | `PROGRAM/Characters/French/init/StoryCharacters.c` ou `TempQuestCharacters.c`, puis `PROGRAM/DIALOGS/*.c` et `PROGRAM/DIALOGS/French/*.h` |
| Réutiliser un PNJ existant | `PROGRAM/DIALOGS/*.c`, éventuellement `PROGRAM/Characters/French/init/*.c`, puis `PROGRAM/QUESTS/*.c` |
| Réutiliser un lieu existant pour une scène | `PROGRAM/Locations/init/*.c` pour vérifier IDs/reloads/locators, puis `PROGRAM/QUESTS/*.c` et `PROGRAM/Characters/French/init/*.c` |
| Ajouter un lieu de quête temporaire sans nouvel asset | `PROGRAM/Locations/init/QuestLocations.c`, puis `PROGRAM/QUESTS/*.c` |
| Modifier le journal de quête | `RESOURCE/INI/TEXTS/FRENCH/QUESTBOOK/quests_texts.txt` |
| Ajouter un message de log ou texte global | `RESOURCE/INI/TEXTS/FRENCH/globals.txt` |
| Changer un dialogue | `PROGRAM/DIALOGS/<nom>_dialog.c` + `PROGRAM/DIALOGS/French/<nom>_dialog.h` |
| Changer le commerce d'une île | `PROGRAM/ISLANDS/Islands_init.c`, éventuellement `PROGRAM/STORE/initStore.c` |
| Changer les stats de marchandises | `PROGRAM/STORE/initGoods.c` |
| Changer les objets de quête | `PROGRAM/ITEMS/initItems.c`, `PROGRAM/ITEMS/itemLogic.c` |
| Changer un navire cible ou une récompense navale | `PROGRAM/Ships/Ships_init.c`, `PROGRAM/CANNONS/Cannons_init.c`, `PROGRAM/QUESTS/*.c` |
| Changer les rencontres mer | `PROGRAM/Encounters/Encounters_init.c`, `PROGRAM/WorldMap/*.c`, `PROGRAM/SEA_AI/*.c` |
| Changer les rencontres terre | `PROGRAM/LandEncounters/LandEnc_init.c`, `PROGRAM/Loc_ai/*.c` |
| Changer le comportement IA d'une scène | `PROGRAM/Loc_ai/*.c`, `PROGRAM/Loc_ai/types/*.c`, `PROGRAM/Loc_ai/templates/*.c`, `PROGRAM/QUESTS/*.c` |

## 11. Règle pratique pour ne pas se tromper
- Commencer par les fichiers `Actif`.
- N'ouvrir les fichiers `Secondaire` que pour comprendre le contrat ou vérifier des locators/types IA.
- Ne jamais brancher une nouvelle logique sur les fichiers `Archive/reference`.
- Ne pas partir de la video ni d'assets binaires : le scope ici est le texte scriptable.