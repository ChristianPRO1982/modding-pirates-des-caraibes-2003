# B1.2 - La Lettre diplomatique et le lieu des rituels - Pilotage

## Objectif

Ce document ordonne l'implémentation de `B1.2a` puis `B1.2b`.

Règle principale :

- une seule modification de fichier à la fois ;
- test entre chaque étape importante.

## Décisions fermées

- `B1.2` suit directement `B1.1`.
- `B1.2a` est une enquête politique.
- `B1.2b` ajoute une enquête urbaine, puis un assaut naval, puis une confrontation terrestre.
- `B1.2a` se ferme et `B1.2b` s'ouvre sur le même trigger chez Silehard.
- `Malcolm` peut donner une aide de triche pendant `B1.2b`.
- l'enquête `B1.2b` passe par `Douwesen`, puis `Falaise de Fleur`, puis un retour a Silehard.
- `Silehard`, et non des soldats anglais, donne la localisation finale du rite.
- le débarquement narratif est `Cote eloignee`.
- le lieu des rituels est une grotte.
- la flotte défensive est composée de `1 fregate` et `1 corvette`.
- le choix du gouverneur rapporte seulement une fidélité differree.
- la guerre démarre quatorze jours après `B1.2b`.

## Ordre recommande

### Étape 1 - Journal `B1.2`

Ajouter ou mettre a jour les textes `PJ_B1_2A` et `PJ_B1_2B`.

### Étape 2 - Entrées dialogue

Brancher :

- gouverneur portugais ;
- Silehard `B1.2a` et `B1.2b`;
- Malcolm `B1.2b`;
- gouverneur français ;
- espion français.

### Étape 3 - Flags globaux

Poser le squelette `B1.2a` / `B1.2b` et les transitions.

### Étape 4 - Scène de vol à Redmond

Implémenter :

- condition de nuit ;
- faux soldats ;
- retrait des objets ;
- mémorisation du choix de rapport.

### Étape 5 - Clôture `B1.2a` et ouverture `B1.2b`

Fermer `B1.2a` au dernier dialogue de colère chez Silehard et ouvrir `B1.2b` sur le même trigger.

### Étape 6 - Malcolm et enquête à Douwesen

Implémenter :

- aide de Malcolm ;
- trois témoignages minimum ;
- usage des expressions hollandaises ;
- renvoi vers le Français.

### Étape 7 - Gouverneur français et espion

Faire :

- présentation au gouverneur ;
- renvoi vers l'espion dans la même pièce ;
- briefing du Français ;
- retour chez Silehard.

### Étape 8 - Localisation finale par Silehard

Implémenter :

- localisation `Cote eloignee`;
- annonce du rite en grotte ;
- préparation du déplacement a `Isla Muelle`.

### Étape 9 - Phase navale

Faire apparaitre :

- `1 fregate` et `1 corvette`;
- condition de destruction totale ;
- débarquement ensuite seulement.

### Étape 10 - Phase terrestre

Implémenter :

- progression vers la grotte ;
- interruption du rite ;
- dialogue du `chef des pretres`;
- combat obligatoire.

### Étape 11 - Échec de récupération

Verrouiller :

- aucun survivant ;
- aucun objet retrouve ;
- aucun indice supplémentaire.

### Étape 12 - Retour final et timer de guerre

Fermer `B1.2b`, lancer le timer de quatorze jours et préparer `B1.3`.

## Logs recommandes

```c
Log_SetStringToLog("PJ B1.2a: mission accepted");
Log_SetStringToLog("PJ B1.2a: fake soldiers stole items");
Log_SetStringToLog("PJ B1.2a: report target memorized");
Log_SetStringToLog("PJ B1.2b: mission accepted");
Log_SetStringToLog("PJ B1.2b: malcolm hint given");
Log_SetStringToLog("PJ B1.2b: douwesen inquiry complete");
Log_SetStringToLog("PJ B1.2b: french spy briefed");
Log_SetStringToLog("PJ B1.2b: isla muelle location confirmed");
Log_SetStringToLog("PJ B1.2b: fleet destroyed");
Log_SetStringToLog("PJ B1.2b: priests dead");
Log_SetStringToLog("PJ B1.2b: war timer started");
```

## Définition de fini

`B1.2` est stable quand les cas suivants sont vérifies :

1. rapport portugais puis transition normale vers `B1.2b`;
2. rapport anglais puis transition normale vers `B1.2b`;
3. Malcolm puis `Douwesen` puis espion français puis retour Silehard ;
4. flotte détruite puis grotte vide d'indices ;
5. timer de quatorze jours qui ouvre bien `B1.3`.
