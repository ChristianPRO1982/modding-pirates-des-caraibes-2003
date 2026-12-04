# B1.1 - Les Fils de l'Ombre d'Inty - Pilotage

## Objectif

Ce document cadre l'ordre recommande pour implémenter `B1.1`.

Il ne remplace pas la spécification technique principale.
Il sert uniquement a maintenir un rythme de travail propre, incrémental et facilement testable.

Règle principale :

- une seule modification de fichier à la fois ;
- test en jeu entre chaque étape importante.

## Principes de travail

- avancer par tranches courtes ;
- verrouiller d'abord la progression de quête, ensuite le confort narratif ;
- réutiliser les surfaces déjà actives autour de Silehard ;
- garder des logs simples et distincts ;
- ne pas brancher plusieurs scènes à la fois si elles partagent les mêmes causes d'erreur.

## Décisions fermées

- `B1.1` commence après la fin de la quête principale.
- Silehard doit être pilote via `PJ Quest B1 Robert Christopher Silehard_dialog.c`.
- `B1.1` remplace la vieille fonction narrative de la quête inca vanilla au lieu de la recopier.
- Le journal doit utiliser un nouveau header dédie, distinct de `blaze_to_incas_collection`.
- `Conceicao_shore_01` est le meilleur candidat courant pour `Havre radieux`.
- `Douwesen_shore_01` est le meilleur candidat courant pour `Plage aux palmiers`.
- Les deux erreurs "parler d'abord au mauvais garde" doivent couter du temps, pas bloquer la quête.

## Décisions encore ouvertes

- quelle plage d'Isla Muelle correspond le mieux a la `Cote eloignee`;
- si les scènes "sur son navire" deviennent de vraies scènes jouables ou une simplification narrative ;
- si les quatre morceaux de statue existent comme vrais objets d'inventaire ou seulement comme flags ;
- quels IDs exacts formeront le premier groupe d'objets incas ;
- quel bras de jungle de Douwesen portera l'indice et le point de fouille.

## Ordre recommande d'implémentation

### Étape 1 - Journal `B1.1`

But :

- ajouter d'abord le header `PJ_B1_1` et ses textes dans `quests_texts.txt`.

Test attendu :

- le jeu charge le journal sans erreur ;
- aucun texte existant n'est casse ;
- le nouveau header est distinct de `blaze_to_incas_collection`.

### Étape 2 - Branche d'entrée chez Silehard

But :

- ajouter uniquement la branche de départ de `B1.1` dans `PJ Quest B1 Robert Christopher Silehard_dialog.c/.h`.

Test attendu :

- le dialogue se charge ;
- la branche `B1.1` apparait seulement après `PJ_end_MQ`;
- l'acceptation pose le bon état de quête ;
- aucun ancien dialogue de Silehard n'est régresse.

### Étape 3 - Flags globaux et verrouillage de progression

But :

- définir les flags `B1.1` et le squelette de progression.

Fichier cible probable :

- `PROGRAM/QUESTS/quests_reaction.c`

Test attendu :

- la quête ne peut pas être démarrée deux fois ;
- le statut de `B1.1` reste stable après sauvegarde/rechargement;
- `B1.2a` reste fermée.

### Étape 4 - Premier groupe d'objets

But :

- choisir la logique du premier groupe d'objets incas ;
- vérifier comment le jeu saura qu'ils sont réunis.

Test attendu :

- la condition de retour vers Silehard est claire ;
- le joueur ne peut pas toucher deux fois la récompense du premier groupe ;
- le journal bascule sur l'étape suivante.

### Étape 5 - Deuxième entretien avec Silehard

But :

- faire passer la quête de la collecte simple a la mission clandestine ;
- lancer la route Isla Muelle.

Test attendu :

- le nom des Fils de l'Ombre d'Inty est introduit ;
- la consigne "ne parler qu'aux Anglais" est explicite ;
- la première récompense est versée une seule fois.

### Étape 6 - PNJ temporaires de `B1.1`

But :

- déclarer les six PNJ minimaux de `B1.1` dans `TempQuestCharacters.c`.

Test attendu :

- le jeu démarre ;
- les PNJ existent sans forcement être encore visibles ;
- les modelés retenus ne cassent pas le chargement.

### Étape 7 - Isla Muelle

But :

- faire apparaitre le contact anglais et le soldat espagnol ;
- gérer le mauvais premier interlocuteur et le retour après un jour.

Test attendu :

- parler a l'Espagnol fait fuir le contact ;
- revenir trop tôt ne le fait pas revenir ;
- revenir après un jour relance correctement la scène ;
- parler d'abord a l'Anglais ouvre la suite.

### Étape 8 - Remise des pieds

But :

- finaliser la première remise de morceau et envoyer le joueur à Conceicao.

Test attendu :

- les pieds ne sont donnes qu'une seule fois ;
- l'état `muelle_done` est stable ;
- le journal pointe vers `Conceicao`.

### Étape 9 - Conceicao

But :

- reproduire le pattern Isla Muelle avec le garde portugais ;
- rester strictement cohérent avec la consigne de Silehard.

Test attendu :

- la punition est identique à Isla Muelle ;
- le contact revient après un jour ;
- la remise du corps n'est pas duplicable.

### Étape 10 - Douwesen

But :

- casser la répétition ;
- laisser le Hollandais rediriger vers l'Anglais sans échec ;
- remettre les bras et l'indice de jungle.

Test attendu :

- aucune fuite à Douwesen ;
- parler au Hollandais ou a l'Anglais permet d'avancer ;
- le journal passe bien a la phase exploration.

### Étape 11 - Indice et fouille

But :

- placer l'indice autochtone ;
- gérer la fouille et l'obtention de la tête.

Test attendu :

- l'indice n'est pas trouvable avant l'étape Douwesen ;
- la fouille ne peut pas être rejouée a l'infini ;
- la tête est obtenue une seule fois ;
- le retour à Redmond devient disponible.

### Étape 12 - Entretien final avec Silehard

But :

- remettre la statue complete ;
- payer la récompense finale ;
- poser le doute sur Silehard ;
- déverrouiller `B1.2a`.

Test attendu :

- la statue complete est bien vérifiée ;
- Silehard reste ambigu ;
- la récompense finale n'est donnée qu'une seule fois ;
- le journal se ferme ;
- `B1.2a` devient disponible.

### Étape 13 - Cleanup final

But :

- retirer les PNJ temporaires ;
- neutraliser les conditions de temps et de scène ;
- laisser l'arc dans un état propre pour `B1.2a`.

Test attendu :

- aucun contact `B1.1` encore présent ;
- aucun timer `B1.1` encore arme ;
- le joueur ne peut pas reparler aux PNJ pour réobtenir un morceau.

## Logs recommandes

Utiliser des messages simples :

```c
Log_SetStringToLog("PJ B1.1: intro accepted");
Log_SetStringToLog("PJ B1.1: intro objects complete");
Log_SetStringToLog("PJ B1.1: muelle failed by spanish guard");
Log_SetStringToLog("PJ B1.1: muelle piece obtained");
Log_SetStringToLog("PJ B1.1: conceicao failed by portuguese guard");
Log_SetStringToLog("PJ B1.1: conceicao piece obtained");
Log_SetStringToLog("PJ B1.1: douwesen clue obtained");
Log_SetStringToLog("PJ B1.1: dig completed");
Log_SetStringToLog("PJ B1.1: final report complete");
```

## Pièges a éviter

- Démarrer `B1.1` dans le vieux dialogue de Silehard.
- Réutiliser le header `blaze_to_incas_collection`.
- Vouloir coder les trois plages en une seule salve.
- Brancher les récompenses avant d'avoir valide les états.
- Ajouter trop tôt les détails d'inventaire des quatre morceaux si la progression simple n'est pas encore stable.
- Oublier les retours après un jour sur Isla Muelle et Conceicao.
- Fermer `B1.1` sans poser explicitement l'ouverture de `B1.2a`.

## Définition de fini

`B1.1` est considérée stable quand les chemins suivants sont vérifies :

1. parcours normal sans erreur sur les trois îles ;
2. erreur Isla Muelle puis correction après un jour ;
3. erreur Conceicao puis correction après un jour ;
4. entrée via le Hollandais à Douwesen ;
5. entrée directe via l'Anglais à Douwesen ;
6. retour final a Silehard avec fermeture propre du journal et ouverture de `B1.2a`.
