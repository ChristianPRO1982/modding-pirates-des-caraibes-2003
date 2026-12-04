# B1.4 - Guerre dans les Caraïbes - Pilotage

## Objectif

Ordonner l'implémentation du bloc final a branches.

## Ordre recommande

### Étape 1 - Sélecteur de branche

Calculer la sortie de `B1.3` et poser `pchar.quest_b1_4_branch`.

### Étape 2 - Journal `B1.4`

Ajouter les headers des branches.

### Étape 3 - `B1.4a`

Commencer par la mini-route neutre, la plus courte et la plus structurante.

### Étape 4 - Route commune de fin

Poser les flags et événements de convergence :

- chute de Shango ;
- confrontation Silehard ;
- épilogue sosie.

### Étape 5 - `B1.4c`

Implémenter ensuite la route hispano-portugaise séculière.

### Étape 6 - `B1.4d`

Implémenter la route française complete :

- révélation ecclésiale ;
- fin d'Inty ;
- infiltration de Shango ;
- final naval et duel.

### Étape 7 - `B1.4b`

Traiter la route Shango, qui demandera le plus de ton spécifique.

## Logs recommandes

```c
Log_SetStringToLog("PJ B1.4: branch selected");
Log_SetStringToLog("PJ B1.4a: neutral route started");
Log_SetStringToLog("PJ B1.4b: shango route started");
Log_SetStringToLog("PJ B1.4c: anti-shango route started");
Log_SetStringToLog("PJ B1.4d: church route started");
Log_SetStringToLog("PJ B1.4: silehard final started");
Log_SetStringToLog("PJ B1.4: sosie installed");
```

## Définition de fini

`B1.4` est stable quand :

1. la bonne branche est sélectionnée après `B1.3`;
2. la route neutre peut rebrancher proprement ;
3. chaque branche atteint une forme de confrontation avec Shango ;
4. la convergence finale vers Silehard fonctionne ;
5. l'épilogue du sosie ferme l'arc proprement.
