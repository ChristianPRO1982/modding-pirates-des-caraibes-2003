# B1.3 - La Valse des Félons et Tourne-Casaques - Pilotage

## Objectif

Ordonner l'implémentation d'une campagne modulaire de guerre, pas d'une seule scène.

## Ordre recommande

### Étape 1 - Journal de campagne

Ajouter `PJ_B1_3` et `PJ_B1_3A`.

### Étape 2 - Flags de campagne

Poser :

- mission courante ;
- scores de camp ;
- compteurs de trahison ;
- état français ;
- sortie `B1.4`.

### Étape 3 - Début de guerre

Implémenter le déclenchement automatique après `B1.2b`.

### Étape 4 - Squelette mission 01 a 10

Créer la boucle mission/debrief sans encore finaliser chaque contenu.

### Étape 5 - Scoring et résolutions intermédiaires

Vérifier qu'une mission change bien les scores et que la campagne peut avancer.

### Étape 6 - `B1.3a`

Brancher le kidnaping français après six victoires hispano-portugaises.

### Étape 7 - Résolution finale

Calculer les sept issues et poser `pchar.quest_b1_4_branch`.

## Logs recommandes

```c
Log_SetStringToLog("PJ B1.3: war declared");
Log_SetStringToLog("PJ B1.3: mission assigned");
Log_SetStringToLog("PJ B1.3: mission resolved");
Log_SetStringToLog("PJ B1.3: score updated");
Log_SetStringToLog("PJ B1.3a: daughter kidnapped");
Log_SetStringToLog("PJ B1.3a: daughter rescued alive");
Log_SetStringToLog("PJ B1.3: branch to B1.4 decided");
```

## Définition de fini

`B1.3` est stable quand :

1. la guerre se declenche automatiquement ;
2. une boucle de dix missions peut s'exécuter sans casser les scores ;
3. `B1.3a` peut s'ouvrir et se fermer ;
4. l'une des sept sorties est correctement calculée ;
5. la bonne branche `B1.4` est armée.
