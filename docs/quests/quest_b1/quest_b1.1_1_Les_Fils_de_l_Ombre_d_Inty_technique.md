# B1.1 - Les Fils de l'Ombre d'Inty - Technique

## Overview

`B1.1` ouvre le grand arc `B1 - Shango`.

Cette quête doit :

- installer la confiance entre le joueur et Silehard ;
- rendre Silehard utile et crédible ;
- commencer a le rendre suspect sans preuve ;
- montrer l'existence d'un réseau anglais clandestin en terres ennemies ;
- introduire le nom des Fils de l'Ombre d'Inty comme une ancienne secte supposée disparue ;
- préparer directement `B1.2a`.

Ce document fait autorité pour la logique technique cible de `B1.1`.
Les autres docs du dossier servent de support de pilotage, de journal de quête et de scènes de dialogue.

## Documents

`B1.1` est découpe en quatre documents :

- `docs/quests/quest_b1/quest_b1.1_1_Les_Fils_de_l_Ombre_d_Inty_technique.md`
- `docs/quests/quest_b1/quest_b1.1_2_Les_Fils_de_l_Ombre_d_Inty_pilotage.md`
- `docs/quests/quest_b1/quest_b1.1_3_Les_Fils_de_l_Ombre_d_Inty_questbook.md`
- `docs/quests/quest_b1/quest_b1.1_4_Les_Fils_de_l_Ombre_d_Inty_dialogues.md`

## Scope

`B1.1` doit rester compatible avec le modding par fichiers plats du dépôt.

Contraintes :

- aucun nouvel asset binaire obligatoire ;
- aucun nouveau lieu obligatoire ;
- priorité aux fichiers actifs déjà charges par le runtime ;
- réutiliser le plus possible les personnages, lieux et patterns déjà présents ;
- conserver les changements concentres autour de `PROGRAM/`, `RESOURCE/INI/TEXTS/FRENCH/` et `docs/`;
- garder la narration joueur floue sur la vraie nature de Shango et sur l'activité actuelle d'Inty.

## Point d'entrée runtime

Le point d'entrée de `B1.1` doit partir du Silehard de fin de quête principale, pas du Silehard historique de début de jeu.

Ancrages vérifies dans le repo :

- `PROGRAM/Characters/French/init/Redmond.c` charge `Robert Christopher Silehard` avec `Robert Christopher Silehard_dialog.c` par défaut ;
- `PROGRAM/QUESTS/quests_reaction.c`, événement `PJ_end_MQ`, remplace ce dialogue par `PJ Quest B1 Robert Christopher Silehard_dialog.c`;
- `B1` doit donc s'appuyer sur `PROGRAM/DIALOGS/PJ Quest B1 Robert Christopher Silehard_dialog.c` et `PROGRAM/DIALOGS/French/PJ Quest B1 Robert Christopher Silehard_dialog.h`;
- `B1.1` commence après la fin de la quête principale, dans la fenêtre ou Silehard reste gouverneur exploitable politiquement.

## Ancrages historiques a réutiliser avec prudence

Le dépôt contient déjà une vieille quête inca du jeu de base :

- header de journal `blaze_to_incas_collection`;
- texte de journal dans `RESOURCE/INI/TEXTS/FRENCH/QUESTBOOK/quests_texts.txt`;
- noeuds `incas_collection_complete_node` dans `Robert Christopher Silehard_dialog.c` et `PJ Quest B1 Robert Christopher Silehard_dialog.c`;
- item `icollection` dans `PROGRAM/ITEMS/initItems.c`;
- anciens fragments `STATUE1`, `STATUE2`, `STATUE3` commentes dans `PROGRAM/ITEMS/initItems.c`.

Ces éléments sont utiles comme référence locale, mais `B1.1` ne doit pas simplement recopier `blaze_to_incas_collection`.

Ce qu'on peut réutiliser :

- la surface de dialogue de Silehard ;
- le thème des objets incas ;
- certains patterns de journal et de récompense ;
- éventuellement des icones ou objets de quête existants.

Ce qu'il faut remplacer :

- la logique pirate de Douwesen ;
- la structure de chasse a un capitaine pirate ;
- le header de quête ;
- la narration du jeu de base ;
- les conclusions qui enchainent vers la storyline vanilla.

## Availability

Conditions cibles :

- quête principale terminée ;
- événement `PJ_end_MQ` déjà passe ;
- Silehard déjà bascule sur `PJ Quest B1 Robert Christopher Silehard_dialog.c`;
- `B1.1` non commencée ;
- `B1.2a` non disponible tant que `B1.1` n'est pas terminée.

Point d'entrée joueur :

- parler a Silehard dans `Redmond_Residence`;
- branche de dialogue dédiée `B1.1` dans le fichier `PJ Quest B1 Robert Christopher Silehard_dialog.c`.

## Coré Loop

La boucle cible de `B1.1` est la suivante :

1. Silehard charge le joueur de lui réunir un premier groupe d'objets incas déjà existants.
2. Le joueur rassemble ces objets et revient à Redmond.
3. Silehard récompense le joueur et dévoile une deuxième mission plus discrète.
4. Le joueur collecte successivement les pieds, le corps et les bras d'une statue via trois contacts anglais.
5. Deux des contacts sont en territoire ennemi et utilisent une couverture diplomatique douteuse.
6. Le dernier contact, en territoire allie, livre aussi l'indice menant a la tête enterrée.
7. Le joueur trouve l'indice autochtone dans la jungle, creuse et récupère la tête.
8. Le joueur revient voir Silehard avec la statue complete.
9. Silehard se montre trop enthousiaste, puis se reprend et ouvre la suite de l'arc.

## State Machine

État global conseille pour `B1.1`:

```text
not_started
intro_offer
intro_collect_objects
intro_ready_to_report
statue_offer
muelle_pending
muelle_failed_wait
muelle_ready_ship
muelle_done
conceicao_pending
conceicao_failed_wait
conceicao_ready_ship
conceicao_done
douwesen_pending
douwesen_hint_open
jungle_hint_found
dig_ready
head_found
ready_final_report
completed
closed
```

Flux logique cible :

```text
Silehard available
   |
   v
Intro accepted
   |
   v
First inca objects collected
   |
   v
Second Silehard talk
   |
   v
Isla Muelle contact
   |
   +--> Talk to Spanish first --> wait 1 day --> retry
   |
   v
Feet obtained
   |
   v
Conceicao contact
   |
   +--> Talk to Portuguese first --> wait 1 day --> retry
   |
   v
Body obtained
   |
   v
Douwesen contact
   |
   v
Arms obtained + jungle clue
   |
   v
Hint found
   |
   v
Dig site used
   |
   v
Head obtained
   |
   v
Final Silehard talk
   |
   v
B1.1 completed
```

## Invariants

Les règles suivantes doivent rester vraies :

- `B1.1` ne doit exister qu'en une seule instance à la fois ;
- Silehard reste le seul donneur d'ordre principal de `B1.1`;
- la vraie nature actuelle d'Inty ne doit jamais être confirmée ;
- le joueur ne doit jamais pouvoir perdre définitivement la quête pour avoir parle au mauvais garde sur Isla Muelle ou Conceicao ;
- l'erreur sur Isla Muelle et Conceicao doit couter du temps, pas bloquer l'arc ;
- le contact anglais de Douwesen ne doit pas fuir ;
- les morceaux de statue ne doivent pas pouvoir être obtenus deux fois ;
- la récompense du premier groupe et la récompense finale ne doivent être versées qu'une seule fois ;
- la fin de `B1.1` doit poser explicitement la disponibilité de `B1.2a`.

## Suggested Flags

Noms indicatifs a stabiliser pendant l'implémentation :

| Flag | Rôle |
|---|---|
| `pchar.quest_b1_status` | État global de l'arc `B1` |
| `pchar.quest.b1_subquest` | Sous-quête `B1` actuellement active, ou dernière sous-quête `B1` terminée |
| `pchar.quest.b1_step` | Étape transverse de la sous-quête `B1`, en reprenant les statuts techniques (`intro_collect`, `muelle_pending`, etc.) puis `completed` en fin de quête |
| `pchar.quest_b1_1_status` | État global de la sous-quête `B1.1` |
| `pchar.quest_b1_1_intro_reward_paid` | Première récompense déjà versée |
| `pchar.quest_b1_1_final_reward_paid` | Récompense finale déjà versée |
| `pchar.quest_b1_1_muelle_state` | État local de la scène Isla Muelle |
| `pchar.quest_b1_1_conceicao_state` | État local de la scène Conceicao |
| `pchar.quest_b1_1_douwesen_state` | État local de la scène Douwesen |
| `pchar.quest_b1_1_hint_found` | Indice autochtone trouve |
| `pchar.quest_b1_1_dig_done` | Fouille déjà effectuée |
| `pchar.quest_b1_1_piece_feet` | Pieds obtenus |
| `pchar.quest_b1_1_piece_body` | Corps obtenu |
| `pchar.quest_b1_1_piece_arms` | Bras obtenus |
| `pchar.quest_b1_1_piece_head` | Tête obtenue |
| `pchar.quest_b1_1_intro_item_*` | Suivi des objets du premier groupe |
| `pchar.quest_b1_2a_available` | Déverrouillage de `B1.2a` |

## Quest Header

Header recommande pour le journal :

```text
PJ_B1_1
```

Motif :

- suit le style des ajouts PJ du dépôt ;
- évite toute collision avec `blaze_to_incas_collection`;
- reste lisible pour un futur tri par sous-quêtes `B1`.

## Runtime Surfaces

Fichiers cibles les plus probables :

- `PROGRAM/DIALOGS/PJ Quest B1 Robert Christopher Silehard_dialog.c`
- `PROGRAM/DIALOGS/French/PJ Quest B1 Robert Christopher Silehard_dialog.h`
- `PROGRAM/QUESTS/quests_reaction.c`
- `PROGRAM/Characters/French/init/TempQuestCharacters.c`
- `RESOURCE/INI/TEXTS/FRENCH/QUESTBOOK/quests_texts.txt`

Fichiers possibles selon l'implémentation retenue :

- nouveaux couples de dialogue pour les contacts temporaires ;
- `PROGRAM/ITEMS/initItems.c` si de nouveaux objets de quête sont finalement nécessaires ;
- `RESOURCE/INI/TEXTS/FRENCH/globals.txt` si des logs visibles au joueur sont ajoutes via `GlobalStringConvert()`.

## Dialogue File Strategy

Stratégie recommandée :

- garder Silehard dans `PJ Quest B1 Robert Christopher Silehard_dialog.c`;
- utiliser un dialogue partage pour les contacts anglais de `B1.1`;
- utiliser un dialogue partage pour les gardes ibériques de `B1.1`;
- utiliser un dialogue partage pour le contact hollandais de `B1.1`.

Ainsi, le nombre de fichiers de dialogue reste borne.

Exemple de surface minimale :

- `PROGRAM/DIALOGS/PJ B1.1 English Contact_dialog.c`
- `PROGRAM/DIALOGS/French/PJ B1.1 English Contact_dialog.h`
- `PROGRAM/DIALOGS/PJ B1.1 Iberian Guard_dialog.c`
- `PROGRAM/DIALOGS/French/PJ B1.1 Iberian Guard_dialog.h`
- `PROGRAM/DIALOGS/PJ B1.1 Dutch Contact_dialog.c`
- `PROGRAM/DIALOGS/French/PJ B1.1 Dutch Contact_dialog.h`

## Temporary Characters

Le plus simple est de déclarer les personnages de `B1.1` dans `TempQuestCharacters.c`.

Jeu minimum recommande :

- `PJ_B1_1_EnglishContact_Muelle`
- `PJ_B1_1_SpanishGuard_Muelle`
- `PJ_B1_1_EnglishContact_Conceicao`
- `PJ_B1_1_PortugueseGuard_Conceicao`
- `PJ_B1_1_EnglishContact_Douwesen`
- `PJ_B1_1_DutchContact_Douwesen`

Option utile :

- un identifiant de point de fouille, gère par quête plutôt que comme PNJ.

## Location Plan

Ancrages vérifies ou candidats :

| Usage narratif | Location candidate | Statut |
|---|---|---|
| Bureau de Silehard | `Redmond_Residence` | verrouille |
| Cote éloignée à Isla Muelle | `Muelle_shore` ou `Muelle_shore_02` | a verrouiller |
| Havre radieux à Conceicao | `Conceicao_shore_01` | verrouille |
| Plage aux palmiers à Douwesen | `Douwesen_shore_01` | verrouille |
| Jungle pour l'indice et la fouille | branche `Douwesen_Jungle_01/02/03` | a verrouiller |

Décision technique importante :

- `Conceicao_shore_01` colle déjà au nom `Sunny Haven`, donc c'est un bon ancrage pour `Havre radieux`;
- `Douwesen_shore_01` colle déjà au nom `Palm Beach`, donc c'est un bon ancrage pour `Plage aux palmiers`;
- Isla Muelle demande encore une vérification de cadrage entre les deux plages déjà présentes dans le repo.

## Ship Scène Strategy

Les deux premiers contacts disent vouloir parler sur leur navire.

Trois options techniques existent :

1. vraie scène sur un pont de navire ;
2. scène de quête dans un lieu de navire déjà disponible ;
3. simplification narrative : le PNJ dit "sur mon navire", puis la remise se résout juste après le dialogue.

Recommendation pour la première implémentation :

- verrouiller d'abord la logique de progression et de journal ;
- ne retenir une vraie scène sur navire que si elle reste simple ;
- sinon garder la phrase de couverture dans le dialogue et simplifier la remise.

## Item Strategy

`B1.1` a deux familles d'objets :

### 1. Premier groupe d'objets incas

Objectif :

- réutiliser des objets déjà existants ou déjà plausibles dans le dépôt ;
- éviter de créer des assets ou des définitions nouvelles si ce n'est pas nécessaire.

Ancrages existants :

- `idol`
- `icollection`
- `artefact`
- fragments de statue commentes dans `initItems.c`

Décision de doc :

- le premier groupe doit reposer sur des objets incas déjà présents ou sur un suivi abstrait par flags ;
- la liste exacte des IDs doit être verrouillée par un audit d'items avant le codage final.

### 2. Les quatre morceaux de statue

`B1.1` demande quatre morceaux :

- pieds ;
- corps ;
- bras ;
- tête.

Constat repo :

- `STATUE1`, `STATUE2`, `STATUE3` existent seulement en bloc commente ;
- il n'existe pas encore de quatrième morceau évident ;
- ces trois anciens fragments ne correspondent pas directement a la nouvelle division en quatre parties.

Décision de doc :

- ne pas supposer que les anciens `STATUE1..3` suffisent ;
- prévoir soit quatre nouveaux objets de quête simples, soit un suivi par flags si l'inventaire n'apporte rien au gameplay.

## Reward Model

Récompenses cibles :

- après le premier groupe : argent modère, faible XP éventuelle ;
- après la statue complete : argent raisonnable, XP modérée, confiance accrue de Silehard ;
- aucune récompense exceptionnelle a `B1.1`.

La vraie récompense structurante est narrative :

- Silehard considère le joueur comme fiable ;
- `B1.2a` devient disponible.

## Final State

En fin de `B1.1`, le runtime doit avoir établi au minimum :

- `pchar.quest_b1_1_status = "completed"`
- `pchar.quest_b1_status = "b1_1_completed"` ou équivalent
- `pchar.quest_b1_2a_available = "yes"` ou équivalent
- journal `PJ_B1_1` ferme proprement
- aucun PNJ temporaire `B1.1` encore actif

## Anti-patterns

- Ne pas réouvrir ou étendre `blaze_to_incas_collection` comme si c'était `B1.1`.
- Ne pas accrocher `B1.1` au vieux `Robert Christopher Silehard_dialog.c` si la quête commence bien après `PJ_end_MQ`.
- Ne pas révéler dans `B1.1` que les Fils de l'Ombre d'Inty sont toujours actifs.
- Ne pas faire dépendre la quête d'un seul mauvais clic irréversible sur Isla Muelle ou Conceicao.
- Ne pas multiplier les fichiers de dialogue si un partage simple par rôle suffit.
- Ne pas créer de nouvelle logique de quête dans un fichier archive ou non actif.
