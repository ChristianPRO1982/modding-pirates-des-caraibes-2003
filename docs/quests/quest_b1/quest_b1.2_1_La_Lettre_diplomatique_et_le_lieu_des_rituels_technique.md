# B1.2 - La Lettre diplomatique et le lieu des rituels - Technique

## Overview

`B1.2` couvre deux sous-quêtes consécutives :

- `B1.2a - La Lettre de cachet et le cadeau diplomatique`
- `B1.2b - La Lettre derobee`

Ce bloc doit :

- transformer la confiance acquise en `B1.1` en implication politique ;
- faire disparaitre la lettre et le cadeau diplomatique ;
- introduire les faux soldats anglais, l'espion français et le lieu des rituels ;
- faire échouer définitivement l'accord Portugal-Angleterre ;
- lancer la guerre après un délai de quatorze jours ;
- préparer `B1.3`.

Ce document fait autorité pour la logique technique cible de `B1.2`.

## Documents

`B1.2` repose sur quatre documents coeur, complètes par deux annexes de dialogues détaillées :

- `docs/quests/quest_b1/quest_b1.2_1_La_Lettre_diplomatique_et_le_lieu_des_rituels_technique.md`
- `docs/quests/quest_b1/quest_b1.2_2_La_Lettre_diplomatique_et_le_lieu_des_rituels_pilotage.md`
- `docs/quests/quest_b1/quest_b1.2_3_La_Lettre_diplomatique_et_le_lieu_des_rituels_questbook.md`
- `docs/quests/quest_b1/quest_b1.2_4_La_Lettre_diplomatique_et_le_lieu_des_rituels_dialogues.md`
- `docs/quests/quest_b1/quest_b1.2_5_La_Lettre_diplomatique_et_le_lieu_des_rituels_dialogues_b1_2a.md`
- `docs/quests/quest_b1/quest_b1.2_6_La_Lettre_diplomatique_et_le_lieu_des_rituels_dialogues_b1_2b.md`

## Scope

Contraintes :

- aucun nouvel asset binaire obligatoire ;
- garder la narration centrée sur le doute, l'enquête et la manipulation politique ;
- `B1.2a` doit être surtout une quête de transport, d'échec et de repositionnement politique ;
- `B1.2b` doit faire basculer vers une enquête urbaine, puis un assaut naval et une confrontation terrestre ;
- la lettre et le cadeau ne doivent pas être récupérables dans `B1.2`;
- la guerre ne doit pas éclater tout de suite, mais après un délai contrôle.

## Availability

Conditions cibles :

- `B1.1` terminée ;
- Silehard déjà sur `PJ Quest B1 Robert Christopher Silehard_dialog.c`;
- `B1.2a` disponible après la fermeture propre de `B1.1`;
- `B1.2b` ouverte par le même trigger qui ferme `B1.2a`;
- `B1.3` disponible automatiquement quatorze jours après la fin de `B1.2b`.

## Quest Headers

Headers recommandes :

```text
PJ_B1_2A
PJ_B1_2B
```

Note complémentaire :

- le dossier contient déjà `quest_b1_shango_history_4_questbook.md`, qui prévoit aussi un livre de bord fil rouge pour l'ensemble de `B1`;
- ce fil rouge n'a pas besoin d'être implémente en même temps que les headers de sous-quête.

## Coré Loop

### B1.2a

1. Le gouverneur portugais remet la lettre et le cadeau au joueur.
2. Le joueur rejoint Redmond.
3. Une scène nocturne declenche l'interception par de faux soldats anglais.
4. Le joueur choisit a quel gouverneur rapporter l'affaire en premier.
5. Silehard entre en colère et ordonne une enquête discrète et rapide.
6. Le même trigger ferme `B1.2a` et ouvre `B1.2b`.

### B1.2b

1. Silehard relance l'enquête et demande d'identifier d'abord le pays des faux soldats.
2. Malcolm peut rappeler explicitement de questionner les habitants des villes.
3. Le joueur mené l'enquête a `Douwesen`.
4. Les témoins confirment l'origine hollandaise des expressions entendues.
5. Les témoins renvoient vers un Français mal habille vu pres des faux soldats.
6. Le joueur retrouve le gouverneur français a `Falaise de Fleur`, puis son espion dans la même pièce.
7. L'espion explique que les Hollandais ont pris la mer vers une île séparée a `Isla Muelle` et qu'un rite va s'y tenir.
8. Le joueur retourne voir Silehard.
9. Silehard donne la localisation finale : `Cote eloignee`, puis la grotte du rite.
10. Le joueur détruit la défense navale de la baie : `1 fregate` et `1 corvette`.
11. Il atteint la grotte et interrompt le rite.
12. Les faux soldats réapparaissent comme prêtres de Shango menés par un `chef des pretres`.
13. Tous meurent au combat sans révéler ou sont les objets.
14. Silehard revient a une colère plus froide, constate que les morts correspondent aux dissidents et affirme avoir repris la main politiquement.
15. Un délai de quatorze jours prepare la guerre.
16. `B1.3` se declenche automatiquement.

## State Machine

État global recommande :

```text
not_started
b1_2a_offer
b1_2a_delivery
b1_2a_redmond_night
b1_2a_stolen
b1_2a_report_choice
b1_2a_completed
b1_2b_offer
b1_2b_malcolm_hint
b1_2b_douwesen_inquiry
b1_2b_french_governor
b1_2b_french_spy
b1_2b_return_silehard
b1_2b_naval_assault
b1_2b_ritual_cave
b1_2b_priests_dead
b1_2b_no_objects
b1_2b_completed
b1_2b_war_timer
b1_3_ready
```

Branche critique :

```text
B1.2a report choice
   |
   +--> report to Portuguese governor
   |
   +--> report to English governor
```

Cette branche :

- ne change pas la narration immédiate de `B1.2b`;
- mémorise seulement une trace de fidélité ;
- sert de bonus diffère à la fin de `B1.3`.

## Invariants

- la lettre et le cadeau ne doivent pas rester utilisables après la scène de vol ;
- les faux soldats ne doivent pas être combattables pendant l'interception ;
- `B1.2a` se termine sur la colère de Silehard, pas sur l'enquête urbaine ;
- l'enquête a `Douwesen` doit confirmer l'origine hollandaise sans révéler encore toute la structure de Shango ;
- Malcolm peut être plus spoilant que les autres PNJ ;
- l'espion français ne doit pas connaître la plage exacte ni la grotte exacte ;
- `B1.2b` doit donner une victoire militaire et un échec diplomatique ;
- aucun survivant prêtre dissident ne doit rester interrogable après la confrontation ;
- le déclenchement de guerre doit être diffère de quatorze jours ;
- le dialogue final de Silehard parle de "quelques semaines", pas d'un délai chiffrable ;
- `B1.3` doit partir automatiquement, pas via un nouveau PNJ aléatoire.

## Suggested Flags

| Flag | Rôle |
|---|---|
| `pchar.quest_b1_2_status` | État global de `B1.2` |
| `pchar.quest_b1_2a_status` | État de `B1.2a` |
| `pchar.quest_b1_2b_status` | État de `B1.2b` |
| `pchar.quest_b1_2a_report_target` | `portugal` ou `england` |
| `pchar.quest_b1_2b_malcolm_hint` | Aide de Malcolm déjà donnée |
| `pchar.quest_b1_2b_douwesen_witnesses` | Nombre de témoignages valides |
| `pchar.quest_b1_2b_french_spy_met` | Espion français informe |
| `pchar.quest_b1_2b_silehard_location_known` | `Cote eloignee` et grotte connues |
| `pchar.quest_b1_2b_fleet_destroyed` | Flotte détruite |
| `pchar.quest_b1_2b_priests_dead` | Tous les prêtres hollandais morts |
| `pchar.quest_b1_2b_letter_missing` | Lettre toujours perdue |
| `pchar.quest_b1_2b_gift_missing` | Cadeau toujours perdu |
| `pchar.quest_b1_2b_war_timer_started` | Timer de quatorze jours lance |
| `pchar.quest_b1_3_available` | Ouverture de `B1.3` |

## Runtime Surfaces

Fichiers cibles probables :

- `PROGRAM/DIALOGS/PJ Quest B1 Robert Christopher Silehard_dialog.c`
- `PROGRAM/DIALOGS/French/PJ Quest B1 Robert Christopher Silehard_dialog.h`
- `PROGRAM/QUESTS/quests_reaction.c`
- `PROGRAM/Characters/French/init/TempQuestCharacters.c`
- `RESOURCE/INI/TEXTS/FRENCH/QUESTBOOK/quests_texts.txt`

Fichiers additionnels probables :

- dialogue du gouverneur portugais ;
- dialogue du gouverneur français ;
- dialogue de Malcolm ;
- dialogue de l'espion français ;
- dialogues des faux soldats anglais ;
- dialogues de témoins a `Douwesen`;
- dialogue du `chef des pretres` et des prêtres hollandais ;
- `globals.txt` si des notifications courtes sont ajoutées.

## Location Anchors

Ancrages vérifies ou candidats :

| Usage narratif | Candidat repo | Statut |
|---|---|---|
| Silehard | `Redmond_Residence` | verrouille |
| gouverneur portugais | `Conceicao_townhall` ou équivalent | a verrouiller |
| arrivée nocturne à Redmond | zone port / ville de `Redmond` | a verrouiller |
| Douwesen, enquête | ville et PNJ civils de `Douwesen` | verrouille au niveau narratif |
| gouverneur français et espion | bureau du gouverneur a `FalaiseDeFleur` | verrouille au niveau narratif |
| Cote éloignée | débarquement de `Isla Muelle`, runtime a vérifier entre `Muelle_shore` et `Muelle_shore_02` | nom narratif verrouille |
| lieu des rituels | grotte a `Isla Muelle` | type verrouille |

## Timer Strategy

Deux usages temporels distincts :

### 1. Attente contextuelle de `B1.2a`

- la scène de vol doit préférer une arrivée nocturne à Redmond.

### 2. Délai politique de `B1.2b`

- à la fin de `B1.2b`, lancer un timer de quatorze jours ;
- pendant ce délai, pas de nouvelle mission `B1`;
- le dialogue final de Silehard parle seulement de "quelques semaines";
- a expiration, poser les relations de guerre et ouvrir `B1.3`.

## Bonus Diffère

Le choix du gouverneur prévenu en `B1.2a` mémorise une fidélité.

Effet cible :

- si le joueur finit `B1.3` du côté cohérent avec son rapport, appliquer un bonus de fin ;
- si le joueur change de camp ou finit neutre, pas de bonus.

Le bonus ne doit toucher que :

- or ;
- XP ;
- éventuellement réputation.

## Final State

En sortie de `B1.2`:

- `B1.2a` et `B1.2b` sont fermées ;
- la lettre et le cadeau restent perdus ;
- la guerre n'est pas encore visible pendant quatorze jours ;
- Silehard affirme avoir repris la main en secret avant l'ouverture de `B1.3`;
- `pchar.quest_b1_3_available` sera pose a l'expiration du timer ;
- la France est encore neutre à ce stade.

## Anti-patterns

- Faire de `B1.2a` une simple cinématique sans enquête jouable.
- Laisser `Douwesen` et la piste du Français en `B1.2a`.
- Rendre récupérables la lettre ou le cadeau en `B1.2b`.
- Donner au joueur une preuve définitive contre Silehard.
- Faire démarrer la guerre immédiatement après le retour final.
- Transformer les dissidents hollandais en représentants officiels de la Hollande.
