# S3 - Par l'Article du Sabre - Pilotage implémentation

## Objectif

Ce document sert uniquement a cadrer l'ordre d'implémentation de la quête `S3 - Par l'Article du Sabre : le Verbe et la Lame decident`.

Il ne remplace pas les fichiers de contexte technique du moteur déjà présents dans le repo.
Il ne doit pas pousser a modifier plusieurs fichiers à la fois.

Règle principale : une seule modification de fichier à la fois, puis test en jeu.

## Principe de travail

- avancer par petites tranches,
- ne modifier qu'un fichier par étape,
- tester chaque étape avant de passer a la suivante,
- conserver des logs avec `Log_SetStringToLog("...")`,
- ne jamais créer de nouveau fichier sensible de quête,
- ne jamais mélanger deux causes possibles dans le même test.

## Décisions fermées

- `S3` devient disponible après `blaze_from_prison_to_residence_complete`.
- `S3` est une quête courte de type `S`, même si sa profondeur morale est plus forte qu'une petite quête classique.
- Le commanditaire apparait en sortie de ville.
- Le commanditaire inspire la méfiance mais reste crédible.
- La cible est soit innocente, soit coupable.
- Le joueur peut interroger des habitants avant de trancher.
- Le prêtre dit toujours la vérité.
- Les autres informateurs peuvent donner une information vraie, fausse ou incertaine.
- La résolution normale tue soit la cible, soit le commanditaire.
- Une fois une résolution atteinte, la quête est terminée.

## Décisions ouvertes

Les points suivants doivent être verrouilles avant intégration complete :

- `S3` est-elle unique ou répétable ?
- Le délai de 2 jours est-il conserve ?
- Que se passe-t-il si le délai expire ?
- Quelles villes sont éligibles ?
- Le commanditaire doit-il apparaitre dans toutes les sorties de ville ou seulement certaines ?
- La cible est-elle placée des l'acceptation ou seulement après une première enquête ?
- Les restrictions chez les marchands sont-elles implémentées tout de suite ou seulement préparées par flag ?
- La récompense de la ville est-elle donnée par un habitant générique, par un officier ou directement via log/journal ?

## Ordre recommande d'implémentation

### Étape 1 - Livre de quête

But : ajouter uniquement les textes `PJ_S3` dans le fichier de journal.

Test attendu :

- le jeu démarre,
- le fichier texte est lu correctement,
- aucun caractère invalide ne s'affiche,
- aucune régression sur les autres livres de quête.

### Étape 2 - Textes de dialogue statiques

But : ajouter les textes nécessaires aux dialogues sans brancher encore toute la logique.

Test attendu :

- les fichiers de dialogue se chargent,
- aucune erreur de parsing,
- les apostrophes et caractères CP1252 sont corrects.

### Étape 3 - PNJ temporaires

But : déclarer le commanditaire et la cible comme PNJ temporaires.

Test attendu :

- le jeu démarre,
- les PNJ existent sans être encore forcement visibles,
- les modelés choisis ne cassent pas le chargement.

### Étape 4 - Spawn du commanditaire

But : faire apparaitre le commanditaire en sortie de ville.

Test attendu :

- le commanditaire apparait au bon endroit,
- il n'apparait pas en double,
- il ne réapparait pas si la quête est déjà active ou terminée.

### Étape 5 - Acceptation et refus

But : brancher le premier dialogue du commanditaire.

Test attendu :

- accepter initialise les flags de quête,
- refuser ferme proprement le dialogue,
- interrompre permet de reparler au commanditaire si c'est le comportement retenu.

### Étape 6 - Tirage de la cible et de sa vérité

But : choisir une cible et déterminer si elle est innocente ou coupable.

Test attendu :

- une seule cible est choisie,
- le genre de la cible est conserve,
- l'état innocent/coupable est conserve après sauvegarde/rechargement,
- le journal mentionne la bonne étape.

### Étape 7 - Enquête auprès des PNJ

But : permettre d'interroger les informateurs.

Test attendu :

- le prêtre donne toujours une information vraie,
- les autres PNJ suivent leur logique de fiabilité,
- les réponses ne bloquent pas la quête,
- interroger plusieurs PNJ ne duplique pas les flags critiques.

### Étape 8 - Dialogue avec la cible

But : permettre au joueur de poursuivre l'enquête, menacer la cible ou la laisser partir.

Test attendu :

- poursuivre l'enquête ne change pas la résolution,
- menacer peut mener au combat après confirmation,
- libérer la cible pose le bon flag pour le retour au commanditaire.

### Étape 9 - Résolution cible tuée

But : finir la quête si le joueur tue la cible.

Test attendu :

- si la cible était coupable : récompense positive,
- si la cible était innocente : récompense mauvaise ou reputational penalty,
- le commanditaire paie selon le scénario,
- cleanup complet après paiement.

### Étape 10 - Résolution cible libérée

But : faire revenir le joueur au commanditaire et déclencher le duel.

Test attendu :

- le commanditaire réagit a la libération,
- le duel se lance proprement,
- si la cible était innocente : bonne résolution,
- si la cible était coupable : mauvaise résolution,
- cleanup complet après combat.

### Étape 11 - Récompenses, réputation et sanctions

But : appliquer les conséquences finales.

Test attendu :

- argent donne une seule fois,
- expérience donnée une seule fois,
- réputation montée ou baissée selon le bon cas,
- restrictions marchands appliquées seulement si la fonctionnalité est confirmée.

### Étape 12 - Nettoyage final

But : supprimer tout état temporaire inutile.

Test attendu :

- plus aucun PNJ S3 temporaire actif,
- aucun dialogue S3 bloque sur des PNJ ordinaires,
- aucun item temporaire si un item est ajoute plus tard,
- aucun flag actif ne permet de relancer une étape terminée.

## Invariants

- Une seule quête `S3` peut être active à la fois.
- Un seul commanditaire `S3` peut exister à la fois.
- Une seule cible `S3` peut exister à la fois.
- La vérité de la cible ne change jamais après tirage.
- Le prêtre ne ment jamais.
- Le joueur ne doit jamais recevoir deux fois la même récompense finale.
- Une résolution finale doit toujours appeler le cleanup.
- Une quête terminée ne doit pas redevenir active sans décision explicite de design.

## Logs recommandes

Utiliser des messages courts et distincts :

```c
Log_SetStringToLog("PJ S3: spawn commanditaire");
Log_SetStringToLog("PJ S3: contrat accepte");
Log_SetStringToLog("PJ S3: cible choisie");
Log_SetStringToLog("PJ S3: cible tuee");
Log_SetStringToLog("PJ S3: cible liberee");
Log_SetStringToLog("PJ S3: commanditaire tue");
Log_SetStringToLog("PJ S3: cleanup final");
```

## Pièges a éviter

- Ne pas utiliser de guillemets typographiques.
- Ne pas utiliser de caractères hors CP1252.
- Ne pas insérer d'accents dans les identifiants.
- Ne pas créer de nouveaux fichiers `quests.c`, `quests_check.c` ou `quests_reaction.c`.
- Ne pas intégrer toutes les branches d'un coup.
- Ne pas brancher les récompenses avant d'avoir valide les fins.
- Ne pas laisser un PNJ temporaire sans cleanup.
- Ne pas faire dépendre la vérité de la cible d'un dialogue rejoue.

## Définition de fini

La quête `S3` est considérée stable quand les quatre chemins principaux sont testes :

1. cible coupable tuée,
2. cible innocente tuée,
3. cible innocente libérée puis commanditaire tue,
4. cible coupable libérée puis commanditaire tue.

Chaque chemin doit vérifier :

- journal correct,
- dialogue correct,
- combat correct si nécessaire,
- récompense ou sanction correcte,
- cleanup complet,
- sauvegarde/rechargement sans casse.
