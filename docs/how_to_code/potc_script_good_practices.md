# Bonnes pratiques pour coder les scripts POTC / Sea Dogs

## Objectif
Ce dépôt modde uniquement des fichiers plats dans `PROGRAM/` et `RESOURCE/`. Le langage ressemble à du C, mais ce n'est pas du C standard : c'est une couche script du moteur Sea Dogs, avec chargement de segments, attributs dynamiques et handlers moteur.

Point pratique important pour ce dépôt :

- les fichiers gameplay historiques sous `PROGRAM/` et `RESOURCE/` doivent être manipulés en `ISO-8859-1`,
- ne pas les rouvrir/sauvegarder en `UTF-8` par défaut,
- un mauvais encodage peut casser les caractères existants ou produire des diffs trompeurs.

Le bon réflexe est :

- modifier peu,
- rester dans les conventions existantes,
- réutiliser lieux, locators et PNJ existants,
- garder une quête lisible de bout en bout.

## 1. Ce que ce "C" est vraiment

### `ref` et `aref`
- `ref` désigne une référence vers un objet script.
- `aref` désigne souvent une référence vers une branche d'attributs.

Exemples vus dans le dépôt :

```c
ref ch;
aref Link, NextDiag;
makeref(ch, Characters[n]);
makearef(Link, Dialog.Links);
```

Implication pratique :

- on manipule surtout des arbres d'attributs,
- pas des structs C strictes,
- beaucoup de champs existent seulement si le script les crée.

Règle pratique importante sur ce moteur :

- si une fonction ou procédure utilise `pchar`, `npchar` ou une autre référence script, la référence doit être redéclarée en début de fonction,
- cette règle vaut aussi pour les petits helpers privés et les fonctions utilitaires, pas seulement pour les grosses procédures de quête,
- ne pas supposer qu'une référence déclarée ailleurs reste disponible,
- pour le personnage joueur, le réflexe sur est : `ref PChar = GetMainCharacter();`

### Attributs dynamiques
Le moteur stocke beaucoup d'état sous forme de chemins d'attributs :

```c
PChar.quest.MyQuest.win_condition.l1 = "location";
PChar.quest.MyQuest.win_condition.l1.location = "Oxbay_town";
NPChar.quest.meeting = "1";
Dialog.CurrentNode = "First time";
```

Bon réflexe :

- vérifier l'existence d'un champ avant de s'appuyer dessus,
- être cohérent dans les noms,
- nettoyer les branches devenues inutiles.

### Chargement de segments
Le moteur charge des fichiers par morceaux avec `LoadSegment()` et les relâche avec `UnloadSegment()`.

Exemples importants :

- `PROGRAM/seadogs.c`
- `PROGRAM/dialog.c`
- `PROGRAM/Characters/characters.c`
- `PROGRAM/Locations/locations.c`

Implication pratique :

- un fichier peut être execute parce qu'il est inclus ou charge par segment,
- un fichier de référence qui "ressemble au bon" n'est pas forcement actif.

## 2. Mécanismes coeur a respecter

### Handlers d'événements
Le moteur combine :

- `#event_handler(...)`
- `SetEventHandler(...)`
- `PostEvent(...)`
- `Event(...)`

Une quête propre s'appuie sur ce mécanisme plutôt que sur des contournements.

### États de quête
Les états vivent souvent sous :

- `PChar.quest.*`
- `NPChar.quest.*`
- `PChar.QuestInfo.*`

Les conditions se définissent via `win_condition`, `fail_condition`, timers, lieux, locators, morts de PNJ, items, cargaison, etc.

### Dialogues
Le couple a respecter est :

- `PROGRAM/DIALOGS/<nom>_dialog.c`
- `PROGRAM/DIALOGS/French/<nom>_dialog.h`

Le `.c` porte la logique.
Le `.h` porte `DLG_TEXT[]`.

Ne jamais modifier seulement un cote si l'autre doit rester cohérent.

Règle critique pour les fichiers de dialogue PotC :

- dans les fichiers `PROGRAM/DIALOGS/*.c`, la première ligne d'un dialogue de type quête ne doit pas commencer par `#include`,
- elle doit commencer par `//nclude`,
- utiliser `#include` en tête de ces dialogues peut provoquer un bug de chargement en jeu.

### IA de lieu
Les scènes de quête vivent beaucoup a travers `LAi_*`:

- `LAi_SetActorType`
- `LAi_ActorDialog`
- `LAi_ActorFollow`
- `LAi_group_MoveCharacter`
- `LAi_SetStayType`
- `LAi_SetGuardianType`

Avant d'utiliser une fonction IA en aveugle, relire :

- `PROGRAM/Loc_ai/doc/functions.txt`
- `PROGRAM/Loc_ai/doc/character_type.txt`

## 3. Règles de travail dans ce dépôt

### Scope strict
On reste dans :

- `PROGRAM/`
- `RESOURCE/INI/TEXTS/FRENCH/`
- `docs/`

Pas de nouveaux assets binaires.
Pas de nouvelles îles, models, skins, sons ou vidéos dans ce workflow.

### Diffs minimaux
Faire le plus petit changement qui atteint l'objectif.

Cela veut dire :

- réutiliser un PNJ existant si possible,
- réutiliser un lieu existant si possible,
- ajouter une branche de dialogue plutôt que dupliquer un gros script,
- ajouter un handler cible plutôt que disperser la logique partout.
- pour un indice papier simple, réutiliser un objet de quête déjà défini avec icone d'inventaire existante plutôt que créer un nouvel asset.

Exemple utile pour ce dépôt :

- `S1_TREASURE_MAP` dans `PROGRAM/ITEMS/items.h` réutilise `legend_copy` comme support léger de "carte" ou d'indice papier.
- dans cette approche, l'icone d'inventaire sert de repère visuel et les vraies explications restent dans le livre de quête.

### Workflow incrémental
Le bon rythme sur ce moteur est de coder `par touches`:

- une petite condition,
- un petit dialogue,
- un seul handler,
- une seule récompense,
- puis test immédiat.

Ce moteur est vieux, permissif sur certains attributs, mais très sensible aux fautes de nommage et aux effets de bord. Une grosse salve de modifications simultanées est beaucoup plus dure a déboguer qu'une suite de petites tranches valides.

Exception pratique :

- un dialogue complet peut être écrit d'un coup si son squelette est déjà clair,
- parce qu'il reste plus localise et plus facile a relire qu'une logique éparpillée entre `QUESTS`, `Characters` et `RESOURCE`.

### Priorité a l'existant
Avant de créer :

- vérifier si le lieu existe déjà dans `PROGRAM/Locations/init/*.c`,
- vérifier si un PNJ temporaire existe déjà dans `PROGRAM/Characters/French/init/*.c`,
- vérifier si une quête proche existe déjà dans `PROGRAM/QUESTS/*.c`,
- vérifier si un dialogue proche existe déjà dans `PROGRAM/DIALOGS/*.c`.

### Réutiliser les locators existants
Les bugs de scène viennent souvent d'un mauvais `location`, `group`, `locator`.

Bonnes sources :

- `PROGRAM/Locations/init/*.c`
- `PROGRAM/Locations/location_init.txt`
- `PROGRAM/Loc_ai/doc/tavern_locators.txt`

### Respecter la branche française du dépôt
Le dépôt suit explicitement le texte français pour :

- `PROGRAM/DIALOGS/French/*.h`
- `RESOURCE/INI/TEXTS/FRENCH/*`
- `PROGRAM/Characters/French/init/*.c`

Si le mod cible ce dépôt, la branche française est la référence de travail.

### Préserver l'encodage des flat files
Quand on édite des fichiers historiques du jeu dans :

- `PROGRAM/`
- `RESOURCE/`

il faut préserver leur encodage `ISO-8859-1`.

Bon réflexe :

- relire le fichier après modification si l'outil a pu réencoder automatiquement,
- se méfier spécialement des outils qui imposent `UTF-8`,
- traiter toute erreur du type `invalid utf-8 sequence` comme un signal que le fichier doit être relu/reecrit en `ISO-8859-1`.

### Règle défensive sur les `switch`
Sur ce moteur legacy, il vaut mieux écrire les `switch` de façon très défensive. Le script PotC ressemble à du C, mais c'est un C interprète legacy, pas un C moderne fiable sur les raccourcis d'écriture :

- mettre un `break;` dans chaque `case`,
- le garder même si le `case` contient déjà un `return`,
- ne pas faire de fallthrough implicite, même volontaire,
- éviter les `case` groupes qui mutualisent un seul bloc final.

En pratique, si un script parait correct mais plante au chargement, vérifier d'abord qu'aucun `case` ne manque de `break;`.

Exemple a éviter :

```c
switch (pchar.quest_S3_status)
{
	case "accepted":
	case "investigation":
	case "candidate_target_kill":
	case "candidate_target_release":
		// bloc partage
	break;
}
```

Forme recommandée :

```c
bool s3_dialogue = false;

switch (pchar.quest_S3_status)
{
	case "accepted":
		s3_dialogue = true;
	break;
	case "investigation":
		s3_dialogue = true;
	break;
	case "candidate_target_kill":
		s3_dialogue = true;
	break;
	case "candidate_target_release":
		s3_dialogue = true;
	break;
}

if (s3_dialogue)
{
	// ajouter les liens ou executer la logique commune ici
}
```

### Règle défensive sur les `string`
Ce langage ressemble à du C, mais ce n'est pas un C standard moderne.

En pratique sur ce moteur, il faut se méfier des comparaisons de `string` combinées avec des operateurs booléens, surtout `||`.

Exemple a éviter :

```c
if ((status == "spawned" || status == "offered") && S3_IsCommanditaireHour())
{
	S3_PlaceCommanditaire(locationId);
	return;
}
```

Ce type d'écriture peut sembler valide, mais il peut faire planter le script ou être mal interprète par le moteur.

Bon réflexe :

- préférer un `switch (status)` quand on teste plusieurs valeurs de `string`,
- ou faire plusieurs `if` simples sépares,
- éviter de supposer que les operateurs booléens sur des expressions de `string` se comportent comme en C standard.

Exemple recommande :

```c
if (S3_IsCommanditaireHour())
{
	switch (status)
	{
		case "spawned":
			S3_PlaceCommanditaire(locationId);
			return;
		break;
		case "offered":
			S3_PlaceCommanditaire(locationId);
			return;
		break;
	}
}
```

Règle pratique :

- pour des nombres ou des booléens, `&&` et `||` restent utilisables normalement,
- pour des `string`, préférer des branches explicites et simples.

## 4. Structure recommandée d'une modif de quête

1. Identifier un point d'entrée dialogue.
2. Poser ou mettre a jour un état sous `PChar.quest.*`.
3. Déclarer une condition de progression claire.
4. Gérer la réaction dans `QuestComplete()` ou `BothQuestComplete()`.
5. Ajouter les textes du journal dans `quests_texts.txt`.
6. Ajouter un message global dans `globals.txt` seulement si nécessaire.
7. Fermer proprement les branches de quête.

### Ton des entrées du journal

- **Journal de bord** (`PJ_B1`) — Chaque entrée est écrite à la première personne, avec un « je » explicite. Le capitaine raconte ce qu’il a vécu, ce qu’il en pense ou ce qu’il compte faire, dans sa propre voix.
- **Livres de quête** (par exemple `PJ_B1_2B`, « La Lettre dérobée ») — Un ton impersonnel convient. Consigner les faits, les indices et l’objectif en cours.
- Dans les deux cas, s’en tenir à ce que le joueur a appris au moment où l’entrée apparaît.

## 5. Nettoyage obligatoire

Ne pas laisser une quête "ouverte partout".

Vérifier à la fin :

- les conditions one-shot sont marquées `.over = "yes"` quand il faut,
- les PNJ temporaires sont retires ou remis a un état stable,
- les dialogues temporaires sont remis au bon fichier/noeud si nécessaire,
- le journal de quête est complete ou ferme,
- les groupes IA n'ont pas été laisses dans un état incohérent.

## 6. Anti-patterns a éviter

- Modifier `*.old` ou `quests_reaction.c.v3` en croyant toucher le runtime.
- Écrire du texte de dialogue dans le `.c` au lieu du header `French/*.h`.
- Réutiliser un `location id` sans vérifier le vrai nom dans `Locations/init/*.c`.
- Lancer un `LAi_Actor*` sur un PNJ non charge dans la location.
- Oublier de désactiver une condition après usage.
- Multiplier les flags `PChar.quest.*` mal nommes et non nettoyés.
- Dupliquer un PNJ entièrement quand une simple branche de dialogue suffit.

## 7. Routine de vérification avant commit

- Le fichier dialogue `.c` a bien son header `.h`.
- Les noms de quête sont identiques partout, sans variante de casse involontaire.
- Les `win_condition` et `fail_condition` pointent sur des handlers réels.
- Les textes de journal existent dans `RESOURCE/INI/TEXTS/FRENCH/QUESTBOOK/quests_texts.txt`.
- Les messages globaux existent dans `RESOURCE/INI/TEXTS/FRENCH/globals.txt` si appelés par `GlobalStringConvert()`.
- Les lieux, groupes et locators existent vraiment.
- Aucun changement n'a été fait dans `PROGRAM` de référence historique par erreur.

## 8. Sources internes a consulter avant de coder

### Documentation moteur déjà presente
- `PROGRAM/Locations/location_init.txt`
- `PROGRAM/Loc_ai/doc/functions.txt`
- `PROGRAM/Loc_ai/doc/character_type.txt`
- `PROGRAM/Loc_ai/doc/tavern_locators.txt`
- `PROGRAM/Loc_ai/doc/sounds.txt`
- `docs/how_to_code/quest_reaction_modularization.md`

### Fichiers de vérité gameplay
- `PROGRAM/seadogs.c`
- `PROGRAM/dialog.c`
- `PROGRAM/QUESTS/quests.c`
- `PROGRAM/QUESTS/quests_check.c`
- `PROGRAM/QUESTS/quests_reaction.c`
- `PROGRAM/QUESTS/both_reaction.c`
- `PROGRAM/Characters/characters.c`
- `PROGRAM/Locations/locations.c`

## 9. Règle simple a retenir
Si une modification n'est pas facile a relire comme une chaîne :

`PNJ -> dialogue -> etat de quete -> condition -> reaction -> journal -> nettoyage`

alors elle est probablement trop dispersée ou trop implicite.
