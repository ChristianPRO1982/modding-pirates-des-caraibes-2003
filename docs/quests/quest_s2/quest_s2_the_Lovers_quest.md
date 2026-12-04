# S2 The Lovers' Quest

## Overview
`S2` désigne une famille de petites quêtes urbaines autour de jeunes amoureux qui cherchent un cadeau de fiançailles. Le joueur rencontre un amoureux dans une ville civilisée, accepte de l'aider, trouve le bijou demande, puis le remet a la demoiselle concernée avant la fin du délai.

La famille contient 7 variantes au total : une par port civilise. Il n'y a pas de variante sur l'île des pirates Quebradas Costillas.

Ce document décrit la version cible a viser pour la suite. `V3` sert ici de référence technique pour comprendre comment la famille était branchée, pas de modele a recopier a l'identique.

## Availability
`S2` n'est pas disponible des le début du jeu au niveau runtime. Dans le dépôt actif, la famille s'ouvre seulement après `blaze_from_prison_to_residence_complete`.

En revanche, l'amoureux ne fait confiance au joueur que si sa réputation est suffisante. La condition de confiance issue de `V3` est conservée :

```c
pchar.reputation > 64
```

Design attendu :

- les amoureux ne peuvent apparaitre qu'après `blaze_from_prison_to_residence_complete`,
- un joueur de mauvaise réputation peut les rencontrer mais ne peut pas accepter leur demande,
- la condition de réputation appartient au dialogue de l'amoureux, pas au spawn,
- cette condition donne du sens au thème : les amoureux ne confient leur avenir qu'a un capitaine juge fiable.

## Quest Loop
La boucle standard `S2` doit rester simple et courte :

1. Un amoureux apparait aléatoirement dans une ville civilisée.
2. Il explique qu'il aime une demoiselle mais qu'il n'a pas les moyens de lui offrir le cadeau de fiançailles qu'elle attend.
3. Il précise qu'il ne reste qu'une semaine avant le retour d'Europe du prétendant le plus sérieux.
4. Le joueur accepte ou refuse d'aider.
5. Si le joueur accepte, une variante `S2` devient active.
6. La demoiselle apparait dans la ville prévue pour cette variante.
7. Le joueur doit obtenir le bijou fixe attendu pour cette ville.
8. Si le joueur remet le bon bijou a temps, la mini-quête est réussie.
9. Si le délai expire, la mini-quête est perdue.
10. La variante concernée ne doit plus être rejouable.

Une seule variante `S2` peut être active à la fois.

## Timeout
Le délai cible est de 7 jours.

Il doit être conserve comme paramètre interne au code, afin d'éviter de disperser la valeur magique dans plusieurs endroits. Le nom exact peut être adapte au style du code existant, mais l'intention doit rester claire :

```c
QUEST_S2_TIMEOUT_DAYS = 7
```

Le timer est arme quand le joueur accepte d'aider l'amoureux.

En cas de réussite, le timer doit être neutralise proprement.

En cas d'expiration, la variante active est marquée comme terminée mais non réussie.

## Spawn Rules
Le spawn reprend l'esprit de `V3`:

- les PNJ `S2` sont retires des locators a chaque entrée de lieu,
- si aucune variante n'est active, le jeu peut faire apparaitre un amoureux éligible,
- le choix est aléatoire par ville, avec un point d'apparition stable,
- si une variante est active, seule la demoiselle correspondante doit apparaitre,
- les amoureux et les demoiselles utilisent des locators de type `goto`,
- la logique principale de spawn reste dans `QuestsCheck_forLocEnter()`.

Le hasard choisit si la rencontre apparait. Il ne doit pas choisir un nouveau locator à chaque fois.

Le bloc debug de `V3`, qui forçait l'apparition des amoureux, peut rester utile comme référence historique mais ne doit pas être conserve comme comportement normal.

## Cities And Fixed Jewels
Les bijoux restent fixes par ville. Ne pas remplacer ce fonctionnement par un tirage aléatoire.

| Variante | Ville | Amoureux | Demoiselle | Lieu amoureux | Lieu demoiselle | Bijou |
|---|---|---|---|---|---|---|
| 1 | Redmond | Llewellyn Brooker | Magdalen Spooner | `Redmond_town_04` | `Redmond_town_03` | `jewelry7` |
| 2 | Falaise de Fleur | Fabrisse De Lucien | Donatienne de La Fayette | `Falaise_De_Fleur_location_02` | `Falaise_De_Fleur_location_03` | `jewelry10` |
| 3 | Conceicao | Florencio Baiano | Violante Pinto | `Conceicao_town` | `Conceicao_town` | `jewelry14` |
| 4 | Isla Muelle | Gregorio de Acosta | Alejandra de Zúñiga | `Muelle_town_02` | `Muelle_town_04` | `jewelry13` |
| 5 | Douwesen | Ghijsbrecht Van Der Hagen | Tjaatje Meilink-Roelofsz | `Douwesen_town` | `Douwesen_town` | `jewelry6` |
| 6 | Greenford | Rawlin Feaver | Astrid Weather | `Greenford_town` | `Greenford_town` | `jewelry15` |
| 7 | Oxbay | Rys Scorer | Valeria Pride | `Oxbay_town` | `Oxbay_town` | `jewelry16` |

Commentaires de prix a garder pres du mapping technique :

```c
// jewelry6 : bague en argent et saphir = 769
// jewelry7 : bague en or et emeraude = 961
// jewelry10 : bague en or et saphir = 1538
// jewelry13 : broche en argent = 1538
// jewelry14 : broche en or = 769
// jewelry15 : pendetif emeraude = 769
// jewelry16 : collier en pierres precieuses = 384
```

Note de nettoyage : dans `V3`, l'id de `Alejandra de Zúñiga` semble contenir une tabulation dans certains appels historiques sous son ancien nom. La cible doit utiliser un identifiant propre et stable, sans tabulation parasite.

## Dialog Design
Les dialogues existants de `V3` doivent être conserves dans leur logique générale :

- l'amoureux aborde le joueur,
- il presente son amour et son manque d'argent,
- il explique le délai d'une semaine,
- le joueur peut accepter ou refuser,
- si la réputation est trop faible, l'amoureux refuse de se confier,
- la demoiselle réagit au nom de l'amoureux,
- elle refuse une demande pauvre ou trop simple,
- elle accepte si le joueur apporte le bon bijou,
- elle remercie ensuite le joueur.

Ne pas transformer `S2` en quête marchande pure. Le coeur de la quête est le petit théâtre romantique : confiance, cadeau, orgueil social, urgence et récompense morale.

## Success Outcome
La réussite se produit quand le joueur remet a la demoiselle le bijou fixe attendu par la variante active.

Comportement attendu :

1. vérifier que le joueur possède le bon bijou,
2. retirer ce bijou de l'inventaire,
3. ajouter l'entrée de journal de réussite,
4. donner les gains de mini-quête,
5. marquer la variante comme terminée,
6. marquer la variante comme réussie,
7. fermer proprement le timer,
8. fermer le journal de quête si aucune suite immédiate n'est a afficher.

Gains de mini-quête a conserver depuis `V3`:

```c
ChangeCharacterReputation(pchar, 7);
AddPartyExp(pchar, 1000 * makeint(pchar.rank));
```

Il n'y a pas de gain d'argent direct dans une mini-quête `S2`.

## Failure Outcome
L'échec se produit quand le timer expire.

Comportement attendu :

1. afficher le log d'échec,
2. ajouter l'entrée de journal d'échec,
3. marquer la variante active comme terminée,
4. ne pas la marquer comme réussie,
5. remettre `pchar.quest_S2_started` a `0`,
6. fermer proprement le timer,
7. empêcher cette variante de réapparaitre.

Correction importante par rapport a `V3`:

- ne pas déduire la variante terminée depuis `pchar.location`,
- utiliser la variante active stockée avant remise a zéro,
- par exemple `pchar.quest_S2_started`, ou une variable équivalente comme `pchar.quest_S2_current_city`.

Cette correction évite qu'un échec en mer, dans une taverne, dans une jungle ou dans une autre ville ferme la mauvaise variante ou ne ferme aucune variante.

## State Model
La cible doit distinguer clairement deux notions :

- `done`: la variante est terminée et ne peut plus être rejouée,
- `success`: la variante a été réussie.

Nommage recommande, a adapter au style exact du dépôt actif :

```c
pchar.quest_S2_Redmond_done
pchar.quest_S2_Redmond_success
pchar.quest_S2_FalaiseDeFleur_done
pchar.quest_S2_FalaiseDeFleur_success
pchar.quest_S2_Conceicao_done
pchar.quest_S2_Conceicao_success
pchar.quest_S2_IslaMuelle_done
pchar.quest_S2_IslaMuelle_success
pchar.quest_S2_Douwesen_done
pchar.quest_S2_Douwesen_success
pchar.quest_S2_Greenford_done
pchar.quest_S2_Greenford_success
pchar.quest_S2_Oxbay_done
pchar.quest_S2_Oxbay_success
```

`pchar.quest_S2_started` peut rester l'indicateur de variante active :

```c
0 = aucune variante active
1 = Redmond
2 = Falaise de Fleur
3 = Conceicao
4 = Isla Muelle
5 = Douwesen
6 = Greenford
7 = Oxbay
```

Le code doit éviter de remettre `pchar.quest_S2_started` a `0` avant d'avoir utilise sa valeur pour fermer la bonne variante.

## Final Encounter
Quand les 7 variantes ont été réussies, Fabiola Rochefort apparait et force une discussion avec le joueur.

La logique de rencontre finale de `V3` est bonne dans l'esprit :

- apparition dans la location courante,
- passage en actor type,
- Fabiola suit le joueur,
- le dialogue se lance obligatoirement,
- le joueur reprend ensuite le contrôle.

Condition cible :

```c
all 7 success flags == true
```

Ne pas déclencher la Ligue des Fleurs Bleues si les 7 variantes sont seulement `done` mais pas toutes `success`.

La Ligue remercie le joueur pour les couples effectivement aides, pas pour les échecs.

## Final Reward
La récompense finale doit être fixe.

Ne pas conserver la récompense variable de `V3` basée sur :

```c
rand(makeint(pchar.skill.Sneak)) + makeint(pchar.rank)
```

Cette formule est historique mais peu lisible et sans lien fort avec le thème romantique de la quête.

Récompense cible :

- 10 x `jewelry6`,
- 10 x `jewelry7`,
- 10 x `jewelry10`,
- 10 x `jewelry13`,
- 10 x `jewelry14`,
- 10 x `jewelry15`,
- 10 x `jewelry16`.

Il ne faut pas ajouter de grosse récompense finale en argent, ni de gros bonus final d'XP. Les mini-quêtes donnent déjà XP et réputation. Le final sert surtout a rentabiliser les dépenses par un coffre de bijoux.

## Repeatability And Complétion
Chaque variante `S2` est jouable une seule fois.

La famille n'est pas répétable au sens strict :

- un amoureux déjà aide ou échoue ne réapparait plus,
- une ville terminée sort du tirage,
- une variante échouée ne peut pas être retentée,
- la rencontre finale est unique,
- après la rencontre finale, `S2` est totalement terminée.

Si certaines variantes sont échouées, la famille peut tout de même cesser de proposer ces villes, mais la rencontre finale de Fabiola ne doit pas se déclencher tant que les 7 variantes ne sont pas réussies.

## Questbook
Le journal de quête reste `PJ_S2`.

Les entrées `V3` servent de référence de structure :

- entrées de route par ville,
- entrée de contexte amoureux,
- entrée de réussite,
- entrée d'échec,
- entrée finale avec Fabiola Rochefort.

Format obligatoire du livre de quête :

```text
TEXT    1
Texte de quete.
TEXT    2
Autre texte.
```

Ne pas utiliser de guillemets typographiques, de points de suspension typographiques ou de caractères hors CP1252.

## Technical Anchors
Points de référence utiles dans le dépôt historique `V3`:

- logique de spawn : `old_version/V3/PROGRAM/QUESTS/quests.c`
- réactions et timers : `old_version/V3/PROGRAM/QUESTS/quests_reaction.c`
- PNJ temporaires : `old_version/V3/PROGRAM/Characters/French/init/TempQuestCharacters.c`
- dialogue amoureux : `old_version/V3/PROGRAM/DIALOGS/PJ Quest S2 amant_dialog.c`
- textes amoureux : `old_version/V3/PROGRAM/DIALOGS/PJ Quest S2 amant_dialog.h`
- dialogue demoiselle : `old_version/V3/PROGRAM/DIALOGS/PJ Quest S2 smjh_dialog.c`
- textes demoiselle : `old_version/V3/PROGRAM/DIALOGS/PJ Quest S2 smjh_dialog.h`
- dialogue final : `old_version/V3/PROGRAM/DIALOGS/PJ Quest S2 Fabiola Rochefort_dialog.c`
- textes final : `old_version/V3/PROGRAM/DIALOGS/PJ Quest S2 Fabiola Rochefort_dialog.h`
- journal `PJ_S2`: `old_version/V3/RESOURCE/INI/TEXTS/FRENCH/QUESTBOOK/quests_texts.txt`

Ancres de lecture utiles :

- `//quest S2`
- `pchar.quest_S2_started`
- `quest_S2_agreeded`
- `quest_S2_timeOut`
- `quest_S2_closed_1`
- `quest_S2_closed_2`
- `quest_S2_lastQuest`
- `quest_S2_lastQuest_closed`
- `PJ_S2`
- `Fabiola Rochefort`

## Notes from V3
Éléments de `V3` a conserver dans l'esprit :

- famille de 7 quêtes urbaines,
- une seule variante active à la fois,
- amoureux places aléatoirement dans les villes,
- demoiselle placée quand la variante est active,
- condition de confiance `pchar.reputation > 64`,
- bijoux fixes par ville,
- gains de mini-quête : réputation `+7` et XP `1000 * rank`,
- rencontre finale forcée par Fabiola Rochefort.

Écarts historiques a corriger :

- `quest_S2_closed_2` ne doit plus utiliser `pchar.location` pour savoir quelle variante fermer,
- le final ne doit plus se déclencher sur les seuls flags `done`,
- il faut distinguer les variantes terminées des variantes réussies,
- la récompense finale ne doit plus dépendre de `rank + Sneak`,
- l'id de `Alejandra de Zúñiga` ne doit pas contenir de tabulation parasite.

## Scope
Cette spec reste volontairement courte :

- elle résume `S2` comme mécanique et famille de quêtes,
- elle reprend la mécanique générale de `V3`,
- elle fixe les corrections de robustesse attendues,
- elle ne crée pas de nouveau fichier de quête sensible,
- elle ne demande pas de nouvel asset graphique,
- elle ne crée pas de nouveau lieu,
- elle ne transforme pas `S2` en système économique ou marchand.

Les détails fins de réécriture des dialogues, des textes de journal ou des locators exacts peuvent être documentes plus tard dans une annexe dédiée si nécessaire.
