# Workflow de création d'une quête sans nouvel asset

## Objectif
Ce workflow sert à créer une nouvelle quête en réutilisant uniquement les fichiers plats du dépôt. Il ne suppose ni nouvelle île, ni nouveau model, ni nouveau son, ni nouvelle video.

Contrainte pratique a garder en tête des le début :

- les fichiers plats historiques du runtime, surtout sous `PROGRAM/` et `RESOURCE/`, sont a préserver en `ISO-8859-1`,
- il faut éviter les sauvegardes automatiques en `UTF-8` qui peuvent corrompre ou reformater silencieusement ces fichiers.

Le cas cible est :

- un lieu existant,
- un PNJ existant ou temporaire,
- un enchainement de dialogues,
- une progression gérée par `PChar.quest.*`,
- un journal de quête dans `RESOURCE/INI/TEXTS/FRENCH/QUESTBOOK/quests_texts.txt`.

## 1. Chaîne complete d'une quête

Une quête propre passe en général par cette chaîne :

1. Choisir un lieu et des locators existants.
2. Choisir ou créer le PNJ de quête.
3. Donner au PNJ un fichier de dialogue.
4. Poser un état initial de quête.
5. Déclarer une ou plusieurs conditions de progression.
6. Traiter la progression dans les handlers de quête.
7. Mettre a jour le journal et les messages visibles.
8. Nettoyer les conditions, scènes et états temporaires.

## 2. Families de fichiers a modifier

### Runtime principal
- `PROGRAM/QUESTS/*.c`
- `PROGRAM/DIALOGS/*.c`
- `PROGRAM/DIALOGS/French/*.h`
- `PROGRAM/Characters/<lang>/init/*.c`
- `PROGRAM/Locations/init/*.c`

### Textes joueur
- `RESOURCE/INI/TEXTS/FRENCH/QUESTBOOK/quests_texts.txt`
- `RESOURCE/INI/TEXTS/FRENCH/globals.txt`

Note d'encodage :

- pour ces fichiers historiques, conserver `ISO-8859-1`,
- vérifier l'encodage avant une grosse série d'édits ou après un copier-coller externe.

### Dans ce dépôt, la branche de travail la plus concrète est
- `PROGRAM/Characters/French/init/*.c`
- `PROGRAM/DIALOGS/French/*.h`

## 3. Étape 1 : choisir un lieu existant

Vérifier les vrais IDs dans :

- `PROGRAM/Locations/init/*.c`
- `PROGRAM/Locations/init/QuestLocations.c`
- `PROGRAM/Locations/location_init.txt`

Ce qu'il faut fixer des le début :

- `location id`
- `locator group`
- `locator name`
- chemins de sortie/reload si la scène change de lieu

Si un lieu temporaire suffit et qu'il existe déjà dans `QuestLocations.c`, le réutiliser plutôt que créer une nouvelle géométrie.

## 4. Étape 2 : choisir ou créer le PNJ

### Réutiliser un PNJ existant
Le plus économique est souvent de réutiliser :

- un tavernier,
- un gouverneur,
- un marchand,
- un PNJ de quête déjà scénario-compatible.

Dans ce cas, on modifie surtout :

- son dialogue,
- son `Dialog.CurrentNode`,
- son état `NPChar.quest.*`,
- éventuellement quelques réactions dans `QUESTS/*.c`.

### Créer un PNJ temporaire
Si besoin, le définir dans un fichier d'init adapte, par exemple :

- `PROGRAM/Characters/French/init/StoryCharacters.c`
- `PROGRAM/Characters/French/init/TempQuestCharacters.c`
- `PROGRAM/Characters/French/init/TempQuestEnemy.c`

Champs a vérifier au minimum :

- `ch.id`
- `ch.name` / `ch.lastname`
- `ch.model`
- `ch.sex`
- `ch.location`
- `ch.location.group`
- `ch.location.locator`
- `ch.Dialog.Filename`
- `ch.greeting`
- type IA via `LAi_*`

## 5. Étape 3 : brancher le dialogue

Créer ou modifier le couple :

- `PROGRAM/DIALOGS/<nom>_dialog.c`
- `PROGRAM/DIALOGS/French/<nom>_dialog.h`

Le `.c` doit :

- lire l'état de la quête,
- offrir les branches utiles,
- poser ou avancer les flags de quête,
- déclencher un évent ou une condition si nécessaire.

Le `.h` doit :

- contenir toutes les lignes `DLG_TEXT[]`,
- rester dans le même ordre que la logique du `.c`.

Bon réflexe :

- faire partir la quête depuis un noeud de dialogue explicite,
- éviter les branches magiques diffuses dans tout le script.

## 6. Étape 4 : poser l'état initial de quête

L'état peut être lance :

- depuis un dialogue,
- depuis l'init d'un personnage,
- depuis un handler de quête précèdent.

Exemples courants :

```c
PChar.quest.MyQuest = "begin";
PChar.quest.MyQuestStage = "talked_to_tavernkeeper";
```

Si la quête doit apparaitre dans le journal :

```c
SetQuestHeader("MyQuest");
AddQuestRecord("MyQuest", "1");
```

Les textes correspondants doivent exister dans :

- `RESOURCE/INI/TEXTS/FRENCH/QUESTBOOK/quests_texts.txt`

## 7. Étape 5 : déclarer la progression

Les conditions sont vérifiées par `PROGRAM/QUESTS/quests_check.c`.

Conditions typiques :

- `location`
- `locator`
- `Timer`
- `NPC_Death`
- `item`
- `Goods`
- `MapEnter`
- `ExitFromLocation`

Exemple de structure :

```c
PChar.quest.MyQuestStep.win_condition.l1 = "location";
PChar.quest.MyQuestStep.win_condition.l1.location = "Oxbay_town";
PChar.quest.MyQuestStep.win_condition = "MyQuestStepComplete";
PChar.quest.MyQuestStep.fail_condition = "MyQuestFailed";
```

## 8. Étape 6 : comprendre le dispatcher de quête

Le point clé du dépôt est dans `PROGRAM/QUESTS/quests.c`.

### Ce qui se passe
- `quests.c` enregistre les handlers et inclut les sous-fichiers de quête.
- Quand une complétion est déclenchée, `quests.c` appelle `QuestComplete()` puis `BothQuestComplete()`.
- `PROGRAM/QUESTS/quests_check.c` peut aussi appeler les deux quand une `win_condition` ou `fail_condition` se résout.

### Lecture pratique
- `PROGRAM/QUESTS/quests_reaction.c`
  A utiliser pour la logique principale de la quête.
- `PROGRAM/QUESTS/both_reaction.c`
  A utiliser pour les réactions partagées, les scènes transverses, ou les patterns déjà factorises.
- `PROGRAM/QUESTS/quests_movie.c`
  A utiliser si la progression demande une mise en scène.
- `PROGRAM/QUESTS/quests_scenes.c`
  A utiliser si la progression est portée par une scène script plus structurée.

## 9. Étape 7 : mettre en scène les personnages

Pour les scènes de quête, on réutilise surtout :

- `ChangeCharacterAddressGroup()`
- `LAi_SetActorType()`
- `LAi_ActorDialog()`
- `LAi_ActorFollow()`
- `LAi_ActorRunToLocation()`
- `LAi_SetStayType()`
- `LAi_group_MoveCharacter()`

Règle importante :

- le PNJ doit être dans le bon lieu et charge au bon moment,
- le locator doit exister,
- le type IA doit correspondre a l'action attendue.

Avant de bricoler, relire :

- `PROGRAM/Loc_ai/doc/functions.txt`
- `PROGRAM/Loc_ai/doc/character_type.txt`

## 10. Étape 8 : journal et messages

### Journal de quête
Ajouter la quête et ses paragraphes dans :

- `RESOURCE/INI/TEXTS/FRENCH/QUESTBOOK/quests_texts.txt`

Structure attendue :

- `#QUEST <id>`
- titre de quête
- `#TEXT <n>`
- texte de l'étape

### Messages globaux
Si la quête utilise `Log_SetStringToLog(GlobalStringConvert(...))`, ajouter les clés dans :

- `RESOURCE/INI/TEXTS/FRENCH/globals.txt`

Ne pas confondre :

- journal de quête -> `quests_texts.txt`
- message bref / rumeur / forme d'adresse / texte global -> `globals.txt`

## 11. Étape 9 : fermer proprement la quête

Checklist de fin de quête :

- `SetQuestHeader(...)` si la quête doit apparaitre au journal
- `AddQuestRecord(...)` pour chaque étape importante
- `CloseQuestHeader(...)` si la quête est terminée
- `win_condition` correctes
- `fail_condition` correctes
- conditions one-shot marquées `.over = "yes"` si nécessaire
- PNJ temporaires retires ou remis dans un état stable
- dialogues temporaires rendus a leur fichier/noeud normal si nécessaire

Exemples de nettoyage fréquents :

```c
PChar.quest.MyQuestStep.over = "yes";
Characters[GetCharacterIndex("MyNPC")].Dialog.Filename = "old_dialog.c";
Characters[GetCharacterIndex("MyNPC")].Dialog.CurrentNode = "First time";
CloseQuestHeader("MyQuest");
```

## 12. Workflow minimal recommande

### Cas standard "nouvelle quête sur lieu existant"
1. Choisir un port, une taverne ou un lieu de ville existant.
2. Réutiliser un PNJ ou en déclarer un temporaire.
3. Ajouter une branche de dialogue qui lance la quête.
4. Poser `SetQuestHeader()` et `AddQuestRecord("...","1")`.
5. Ajouter une `win_condition` simple : lieu, locator, timer, ou mort de PNJ.
6. Gérer cette complétion dans `quests_reaction.c`.
7. Ajouter le texte de l'étape suivante dans `quests_texts.txt`.
8. Fermer les conditions inutiles et nettoyer les PNJ.

## 13. Pièges fréquents

- Modifier `quests_reaction.old` au lieu de `quests_reaction.c`.
- Oublier le header `PROGRAM/DIALOGS/French/*.h`.
- Utiliser un mauvais `location id` en se fiant au nom affiche au lieu de l'ID runtime.
- Lancer une scène sur un locator inexistant.
- Poser une `win_condition` sans la désactiver ensuite.
- Ajouter un texte de journal sans l'appeler via `AddQuestRecord()`.
- Ajouter un `GlobalStringConvert()` sans la clé dans `globals.txt`.
- Sauvegarder un fichier historique en `UTF-8` alors que le dépôt attend ici du `ISO-8859-1`.

## 14. Définition de fini
Une quête est "propre" dans ce dépôt quand un lecteur peut suivre sans deviner :

`init PNJ -> dialogue de depart -> etat PChar.quest -> condition -> handler de completion -> journal -> nettoyage`

Si une de ces étapes manque ou est implicite, il faut resserrer le design avant d'ajouter davantage de logique.
