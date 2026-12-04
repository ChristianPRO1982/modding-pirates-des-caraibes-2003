# S1 Treasure Hunter

## Overview
`S1` désigne une famille de petites quêtes répétables de chasse au trésor. Le schéma général reste simple : un capitaine cherche un navire pour transporter son équipe, promet un partage du butin, mené le joueur jusqu'à une île, puis revient régler le partage une fois l'exploration terminée. La famille se termine par une dernière résolution spéciale sur l'île des pirates.

Ce document décrit la version cible a viser pour la suite. `V3` sert ici de référence technique pour comprendre comment la famille était branchée, pas de modele a recopier a l'identique.

## Trigger
`S1` ne doit pas être disponible au début de partie. La cible est d'ouvrir cette famille seulement quand la quête principale atteint un seuil suffisant.

Concrètement, il faut un point de bascule clair dans les fichiers plats du runtime :

- la quête principale valide un état ou un flag d'ouverture,
- les apparitions `S1` ne deviennent éligibles qu'après cette ouverture,
- avant ce seuil, aucun capitaine `S1` ne doit apparaitre.

Seuil retenu dans le dépôt actif : ouvrir `S1` a `blaze_from_prison_to_residence_complete`.

Ce choix correspond au moment ou la trame principale sort de la prison et relance la circulation vers la résidence de Silehard. Dans le runtime actuel, c'est ce basculement qui arme effectivement les quêtes PJ secondaires.

Point de repère utile pour ne pas confondre les deux moments :

- `Story_WeMadeThem` rétablit techniquement la navigation et les reloads d'Oxbay,
- `blaze_from_prison_to_residence_complete` est le seuil runtime actuellement utilise pour débloquer `S1`.

Note historique : une cible plus tardive autour de `blaze_talk_with_silehard_complete` avait été envisagée. Le dépôt actif est maintenant aligne sur le seuil runtime plus tôtif `blaze_from_prison_to_residence_complete`.

## Quest Loop
La boucle standard `S1` doit rester lisible et répétable :

1. Un capitaine/chasseur de trésor apparait aléatoirement dans une ville.
2. Il propose un contrat clair : il cherche un bateau pour son équipe et le butin sera partage.
3. Le joueur navigue jusqu'à l'île cible, puis poursuit la progression a pied.
4. Une fois la phase terrestre terminée, le capitaine réapparait pour régler le partage.
5. Le joueur accepte le partage ou le refuse.

L'objectif de conception est de garder un cycle court, compréhensible et facile a debugger par étapes.

## Spawn Rules
Le spawn doit être pense par ville, avec un point d'apparition stable du point de vue design :

- la ville éligible dépend du tirage aléatoire,
- dans une ville donnée, le PNJ apparait toujours sur le point prévu pour cette variante,
- le hasard choisit la rencontre, pas un nouveau locator à chaque fois.

Note technique `V3`: le placement réel passait par un helper de type `PlaceCharacter(..., "goto", location)` depuis `quests.c`, plutôt que par un locator code en dur dans la logique principale de progression.

## Minimal Inventory Clue
Pour une première implémentation simple, `S1` peut utiliser une fausse "carte" très légère dans l'inventaire sans nouvel asset graphique :

- réutiliser `S1_TREASURE_MAP` dans `PROGRAM/ITEMS/items.h`,
- cet alias pointe vers `legend_copy`, déjà défini comme objet papier de quête,
- l'icone sert seulement de repère visuel dans l'inventaire,
- le vrai guidage reste détaille dans `RESOURCE/INI/TEXTS/FRENCH/QUESTBOOK/quests_texts.txt`.

Cycle recommande pour cette version simple :

1. donner l'objet au moment ou le contrat est accepte,
2. laisser le journal porter les indications de route,
3. retirer l'objet a la résolution normale, a la rupture par combat, ou a la fermeture finale de la famille.

## Outcomes
Trois sorties principales doivent être prévues :

### Réussite normale
Le joueur accepte le partage. Le butin est partage comme promis et la famille `S1` peut continuer avec d'autres variantes tant que la boucle globale n'est pas terminée.

### Échec de recherche
Le joueur termine la route sans trouver le trésor attendu. Le capitaine repart avec l'affaire telle quelle et la famille peut réapparaitre plus tard via une autre variation.

### Refus du partage
Si le joueur refuse le partage, la résolution devient un combat. Dans `V3`, cela correspondait a `4` adversaires au total : le chef et `3` excellents bretteurs. Si le joueur gagne, il conserve tout le butin, mais la famille `S1` s'arrête alors définitivement.

## Repeatability And Complétion
Une variation individuelle `S1` peut réapparaitre selon le hasard tant que toutes les variations normales n'ont pas été jouées au moins une fois.

La bascule finale doit être explicite :

- après que toutes les quêtes normales ont été vues au moins une fois, il n'y a plus de carte au trésor standard,
- un dernier indice oriente vers l'île des pirates,
- la dernière quête boucle sur cette destination spéciale,
- après cette dernière résolution, `S1` est totalement terminée.

Autrement dit, `S1` peut être répétable pendant sa phase normale, mais sa conclusion globale doit être définitive.

## Technical Anchors
Points de référence utiles dans le dépôt historique `V3`:

- logique de famille : `old_version/V3/PROGRAM/QUESTS/quests_reaction.c`
- apparitions et placements des PNJ : `old_version/V3/PROGRAM/QUESTS/quests.c`
- condition spéciale de fouille : `old_version/V3/PROGRAM/QUESTS/quests_check.c`
- PNJ temporaires : `old_version/V3/PROGRAM/Characters/French/init/TempQuestCharacters.c`
- textes de journal `PJ_S1`: `old_version/V3/RESOURCE/INI/TEXTS/FRENCH/QUESTBOOK/quests_texts.txt`

Ancres de lecture utiles :

- `GenerateTreasureHunterQuests()`
- `TreasureHunterNextStep()`
- `QuestsCheck_forLocEnter()`
- `locator_PJ`
- `#QUEST PJ_S1`

Seuil de référence dans le dépôt actif :

- `PROGRAM/QUESTS/quests_reaction.c`: `Story_WeMadeThem` pour la réouverture technique d'Oxbay
- `PROGRAM/QUESTS/quests_reaction.c`: `pchar.quest.main_line = "blaze_talk_with_silehard"` avant l'entretien avec Silehard
- `PROGRAM/QUESTS/quests_reaction.c`: `blaze_from_prison_to_residence_complete` comme seuil runtime retenu pour débloquer `S1`

## Notes from V3
Écarts historiques a garder en tête sans les reproduire automatiquement :

- l'initialisation `S1` arrivait plus tôt que la cible retenue ici,
- les dialogues étaient fortement dupliques selon les îles,
- l'ensemble était très sensible aux flags `pchar.quest_S1_*`.

## Scope
Cette spec reste volontairement courte :

- elle résume `S1` comme mécanique et famille de quêtes,
- elle ne liste pas les vingt routes ou indices un par un,
- elle ne crée ni nouvel asset, ni nouveau lieu, ni nouveau système hors fichiers plats.

Les détails fins de routes, coordonnées ou textes de journal peuvent être documentes plus tard dans une annexe dédiée si nécessaire.
