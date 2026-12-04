# B1.3 - La Valse des Félons et Tourne-Casaques - Technique

## Overview

`B1.3` couvre :

- `B1.3 - La Valse des Felons et Tourne-Casaques`
- `B1.3a - Kidnaping de la fille du gouverneur francais`

Cette partie est la campagne de guerre de l'arc `B1`.

Elle doit :

- faire vivre la "drôle de guerre" issue de `B1.2`;
- donner au joueur dix missions de guerre et de duplicité ;
- mémoriser ses fidélités, trahisons et succès ;
- ouvrir éventuellement l'entrée de la France via `B1.3a`;
- produire l'issue politique qui branche vers `B1.4a`, `B1.4b`, `B1.4c` ou `B1.4d`.

## Documents

- `docs/quests/quest_b1/quest_b1.3_1_La_Valse_des_Felons_et_Tourne_Casaques_technique.md`
- `docs/quests/quest_b1/quest_b1.3_2_La_Valse_des_Felons_et_Tourne_Casaques_pilotage.md`
- `docs/quests/quest_b1/quest_b1.3_3_La_Valse_des_Felons_et_Tourne_Casaques_questbook.md`
- `docs/quests/quest_b1/quest_b1.3_4_La_Valse_des_Felons_et_Tourne_Casaques_dialogues.md`

## Scope

`B1.3` n'est pas une seule mission longue mais une campagne.

Contraintes :

- dix missions principales maximum ;
- une même ossature doit supporter plusieurs choix de loyauté ;
- `B1.3a` reste une branche latérale structurelle, pas une quête complètement séparée du reste de la campagne ;
- les résultats doivent pouvoir se résumer par des compteurs et quelques flags clefs ;
- la France reste neutre jusqu'à l'événement de la fille du gouverneur.

## Availability

Conditions cibles :

- `B1.2b` terminée ;
- timer de quatorze jours arrive a son terme ;
- relations de guerre posées ;
- `pchar.quest_b1_3_available = "yes"`.

## Quest Headers

Headers recommandes :

```text
PJ_B1_3
PJ_B1_3A
```

## Campaign Model

La campagne `B1.3` doit être pensée comme une boucle :

1. attribution de mission ;
2. exécution ;
3. debriefing ;
4. lecture de loyauté / trahison ;
5. mise a jour des scores ;
6. mission suivante.

## Mission Families

la première moitier, les anglais font des coups bas alors que les espagnols sont plus pour des missions de guerre franche. La deuxième moitier, les anglais muscle le jeu car ils perdent du terrain et les espagnols essais des coups fourbes. Effet miroir.
Dans le récit : "Les espagnols gagnent les premières batailles pendant que les anglais s'organise et essai de déstabiliser l'adversaire. Silehard n'est pas un maître de guerre et préfère mener sa barque. Puis les espagnols montrent quelques signes de faiblesse et les anglais en profite pour muscler leurs attaques directes. Les espagnols répliquent par des sabotages.

Les dix missions n'ont pas encore toutes leur nom final, mais elles doivent rester dans ces familles :

1. pour les anglo-hollandais : sabotage ;
2. pour les hispano-portugais : couler un navire de poudre ;
3. pour les hispano-portugais : couler un navire de nouvelles armes puissantes ;
4. pour les anglo-hollandais : escorte d'un navire à bon port ;
5. pour les hispano-portugais : action navale limitée, destruction d'une flotille légère de transport de troupe ;
6. pour les anglo-hollandais : arraisonner un bateau enemi pour connaître les plans de bataille ;
7. pour les anglo-hollandais : couler le navire d'un amiral ;
8. pour les anglo-hollandais : détruire une flotille de guerre ;
9. pour les hispano-portugais : sabotage ;
10. pour les hispano-portugais : prendre part à une bataille ouverte où les deux camps sont à forces égales.

## State Machine

État global recommande :

```text
not_started
war_declared
mission_01_open
mission_01_done
mission_02_open
...
mission_10_open
mission_10_done
b1_3a_offer
b1_3a_active
b1_3a_completed
campaign_resolution
b1_4_ready
```

## Scoring Model

Compteurs recommandes :

| Flag | Rôle |
|---|---|
| `pchar.quest_b1_3_score_england_holland` | Points donnes au camp anglo-hollandais |
| `pchar.quest_b1_3_score_spain_portugal` | Points donnes au camp hispano-portugais |
| `pchar.quest_b1_3_betrayal_count` | Nombre de trahisons ouvertes |
| `pchar.quest_b1_3_missions_completed` | Missions principales accomplies |
| `pchar.quest_b1_3_alignment` | Tendance finale du joueur |

## Résolution Families

Sept fins cibles au niveau politique :

1. neutre ;
2. allie Angleterre-Hollande ;
3. incorpore Angleterre-Hollande ;
4. héro Angleterre-Hollande ;
5. allie Espagne-Portugal ;
6. incorpore Espagne-Portugal ;
7. héro Espagne-Portugal.

Ces fins doivent ensuite déterminer le branchement vers `B1.4`.

## `B1.3a` Trigger

Condition narrative cible :

- si le joueur a obtenu six victoires confirmées pour le camp hispano-portugais ;
- si la France est encore neutre ;
- alors le gouverneur français signale le kidnaping de sa fille.

`B1.3a` doit :

- prouver que Shango veut maintenir la France hors du conflit ;
- permettre de sauver la fille vivante ;
- ouvrir ensuite la possibilité de `B1.4d`.

## France Entry Logic

États minimaux :

- `not_considering_entry`
- `considering_entry`
- `daughter_kidnapped`
- `daughter_rescued_alive`
- `france_enters_war`
- `france_remains_neutral`

## Runtime Surfaces

Fichiers cibles probables :

- `PROGRAM/QUESTS/quests_reaction.c`
- `PROGRAM/DIALOGS/...` des gouverneurs et contacts de guerre
- `PROGRAM/Characters/French/init/TempQuestCharacters.c`
- `RESOURCE/INI/TEXTS/FRENCH/QUESTBOOK/quests_texts.txt`

Fichiers potentiellement touches plus tard :

- relations entre nations ;
- éventuels PNJ-officiers recrutables ;
- navires et escortes de mission.

## Suggested Flags

| Flag | Rôle |
|---|---|
| `pchar.quest_b1_3_status` | État global de campagne |
| `pchar.quest_b1_3_current_mission` | Mission active `01..10` |
| `pchar.quest_b1_3_score_england_holland` | Score camp 1 |
| `pchar.quest_b1_3_score_spain_portugal` | Score camp 2 |
| `pchar.quest_b1_3_betrayal_count` | Trahisons |
| `pchar.quest_b1_3a_status` | État de la fille du gouverneur |
| `pchar.quest_b1_france_status` | État politique français |
| `pchar.quest_b1_3_final_outcome` | Une des 7 résolutions |
| `pchar.quest_b1_4_branch` | Branche suivante retenue |

## Branches to `B1.4`

Sorties cibles :

- neutre -> `B1.4a`
- route Shango / anglo-hollandaise -> `B1.4b`
- route hispano-portugaise sans France salvatrice -> `B1.4c`
- route hispano-portugaise avec France engagée et fille sauvée -> `B1.4d`

## Anti-patterns

- Écrire dix quêtes sans ossature commune.
- Faire de `B1.3a` une quête indépendante sans effet géopolitique.
- Ne mémoriser que le dernier camp choisi au lieu d'un historique de campagne.
- Oublier de préparer la branche `B1.4` à la fin de `B1.3`.
