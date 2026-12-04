# Modulariser `quests_reaction.c`

## Objectif
Ce memo fixe une direction simple pour faire grossir lès quêtes sans continuer a entasser toute la logique dans `PROGRAM/QUESTS/quests_reaction.c`.

La recommandation générale est :

- oui, il est opportun de créer des fichiers `.c` dédiés par famille de quêtes,
- non, il ne faut pas casser le point d'entrée central du moteur,
- le bon modele est un `dispatcher central + sous-modules de famille`.

Pour une famille comme `S1`, un fichier du type `quests_reaction_s1.c` est donc une bonne idée.

## 1. Pourquoi c'est opportun

## Constat actuel
Le dépôt assemble déjà plusieurs modules dans `PROGRAM/QUESTS/quests.c` via des `#include`:

- `quests_abordage.c`
- `quests_check.c`
- `quests_movie.c`
- `characters_task.c`
- `quests_scenes.c`
- `both_reaction.c`
- `quests_reaction.c`

Ce point est important :

- le moteur n'impose pas un unique gros fichier de quêtes,
- il accepte déjà un assemblage en plusieurs fichiers plats,
- le vrai point sensible est le `dispatcher`, pas le nombre de fichiers.

## Bénéfices attendus
Découper par famille de quête apporte :

- une lecture plus simple,
- moins de collisions de noms et de flags,
- un debug plus local,
- une meilleure reprise par Codex ou par un humain,
- des diffs plus petits.

Pour un moteur ancien et sensible au nommage, ce gain de lisibilité vaut beaucoup.

## 2. Ce qu'il ne faut pas faire

### Ne pas supprimer le point d'entrée central
`quests.c` continue d'appeler :

- `QuestComplete()`
- `BothQuestComplete()`

Le moteur et lès `win_condition` restent donc branches sur ce contrat.

Il ne faut pas remplacer ce schéma par :

- plusieurs points d'entrée concurrents,
- des handlers de complétion disperses sans routeur central,
- une logique qui saute directement d'un dialogue a dix helpers sans dispatcher clair.

### Ne pas tout déplacer d'un coup
Il ne faut pas essayer de refactorer tout `quests_reaction.c` en une seule passe.

La bonne méthode reste :

- sortir une famille cohérente,
- tester,
- puis sortir la suivante si besoin.

### Ne pas mettre toute la quête dans un seul nouveau fichier
Une famille comme `S1` ne vivra jamais uniquement dans `quests_reaction_s1.c`.

Elle touchera aussi, selon lès cas :

- `PROGRAM/QUESTS/quests.c`
- `PROGRAM/QUESTS/quests_check.c`
- `PROGRAM/DIALOGS/*.c`
- `PROGRAM/DIALOGS/French/*.h`
- `PROGRAM/Characters/French/init/*.c`
- `RESOURCE/INI/TEXTS/FRENCH/QUESTBOOK/quests_texts.txt`

Le nouveau fichier doit porter le coeur des réactions, pas prétendre absorber tout le gameplay.

## 3. Structure recommandée

### Garder `QuestComplete()` comme routeur principal
Le plus propre est de garder dans `quests_reaction.c` un point d'entrée unique :

```c
void QuestComplete(string sQuestName)
{
	if (QuestComplete_S1(sQuestName)) return;
	if (QuestComplete_S2(sQuestName)) return;
	if (QuestComplete_M1(sQuestName)) return;

	switch(sQuestName)
	{
		// quetes historiques ou logique transversale restante
	}
}
```

### Chaque famille renvoie `true` si elle a traite la quête
Exemple de forme pour `S1`:

```c
bool QuestComplete_S1(string sQuestName)
{
	switch(sQuestName)
	{
		case "quest_S1_agreeded":
			// logique S1
			return true;

		case "quest_S1_closed":
			// logique S1
			return true;
	}

	return false;
}
```

Ce pattern est adapte a ce dépôt parce qu'il :

- garde une entrée unique,
- localise lès `case` de la famille,
- évite un `switch` géant encore plus gros.

## 4. Emplacement conseille

### Fichiers recommandes
Pour une modularisation progressive, la famille de fichiers suivante est saine :

- `PROGRAM/QUESTS/quests_reaction_s1.c`
- `PROGRAM/QUESTS/quests_reaction_s2.c`
- `PROGRAM/QUESTS/quests_reaction_m1.c`

Eventuellement plus tard :

- `PROGRAM/QUESTS/quests_reaction_misc.c`

si quelques cas transverses restent sans vraie famille.

### Inclusion
Le nouveau fichier doit être inclus par `PROGRAM/QUESTS/quests.c` avec lès autres modules.

Le plus simple est de le placer avant `quests_reaction.c`, afin que ses fonctions soient déjà connues lorsque `QuestComplete()` lès appelle.

## 5. Répartition des responsabilités

### `quests.c`
A garder pour :

- lès `#include`,
- lès handlers globaux,
- le dispatch général du moteur,
- lès hooks de type `EVENT_LOCATION_LOAD`.

Si une famille de quête a un système global d'apparition en ville, il est normal qu'une petite partie reste ici ou soit appelée depuis ici.

### `quests_reaction_s1.c`
A garder pour :

- lès `case "quest_S1_*"` de progression,
- lès helpers purement `S1`,
- lès nettoyages et fermetures de la famille,
- lès récompenses et bascules d'état `S1`.

### `quests_check.c`
A toucher seulement si la famille a besoin d'une vraie nouvelle condition moteur.

Exemple :

- un test spécial de locator,
- une condition custom comme l'ancien `locator_PJ`.

Sinon, mieux vaut rester sur lès conditions standard déjà disponibles.

### `both_reaction.c`
A réserver aux réactions partagées ou vraiment transverses.

Ne pas y déplacer une famille complete uniquement pour "faire de la place".

## 6. Stratégie de migration conseillée

### Étape 1
Créer `quests_reaction_s1.c` avec seulement :

- `QuestComplete_S1(string sQuestName)`
- quelques helpers `S1_*`

### Étape 2
Déplacer uniquement lès `case` `S1` lès plus identifies :

- acceptation,
- progression,
- clôture,
- final pirate.

### Étape 3
Laisser provisoirement :

- l'apparition globale,
- lès conditions spéciales,
- certains helpers anciens

dans leur fichier actuel si cela évite une grosse casse.

### Étape 4
Quand la famille tourne proprement, seulement ensuite :

- sortir lès helpers restants,
- nettoyer lès flags,
- harmoniser le nommage.

## 7. Convention pratique recommandée

### Nommage de fonctions
Pour une famille `S1`, préférer :

- `bool QuestComplete_S1(string sQuestName)`
- `void S1_StartQuest(...)`
- `void S1_SetNextStep(...)`
- `void S1_CloseQuest(...)`

plutôt que des helpers génériques au nom flou.

### Nommage des handlers
Garder lès noms historiques si le code lès utilise déjà :

- `quest_S1_*`
- `pchar.quest_S1_*`
- `PJ_S1`

mais éviter d'introduire de nouvelles variantes concurrentes.

## 8. Décision recommandée
Pour ce dépôt, la décision pratique est :

- oui a `quests_reaction_s1.c`,
- oui a une modularisation par famille,
- non a une refonte totale immédiate,
- oui a un `QuestComplete()` central qui délègue.

En bref :

`un gros routeur stable + des sous-fichiers lisibles`

est la meilleure forme pour ce moteur et pour ce projet.