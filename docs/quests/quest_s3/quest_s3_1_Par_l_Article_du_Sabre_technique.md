# S3 - Par l'Article du Sabre : le Verbe et la Lame décident

## Overview

`S3` désigne une quête moyenne de jugement moral autour d'un contrat d'assassinat. Un commanditaire peu fréquentable approche le joueur a la sortie d'une ville et lui demande d'éliminer une cible locale. La cible peut être coupable ou innocente. Le joueur doit donc interroger plusieurs habitants avant de choisir entre exécuter la cible ou la laisser partir puis affronter le commanditaire.

Cette spec décrit uniquement la partie technique cible. Les PNJ, noms, dialogues, textes détailles et variantes narratives sont documentes dans des annexes séparées.

En cas de conflit entre les documents, ce fichier technique fait autorité pour la logique de quête. Les autres fichiers servent de support de contenu, de pilotage ou de référence narrative.

## Documentations

`S3` possède plusieurs documents de cadrage :

- `docs/quests/quest_s3_1_Par_l_Article_du_Sabre_technique.md` : document d'entrée et référence principale pour la logique technique.
- `docs/quests/quest_s3_2_Par_l_Article_du_Sabre_pilotage.md` : ordre de travail recommande, sans doublonner le contexte technique du repo.
- `docs/quests/quest_s3_3_Par_l_Article_du_Sabre_questbook.md` : textes du livre de quête, avec une version a placeholders et une version générique sans placeholders.
- `docs/quests/quest_s3_4_Par_l_Article_du_Sabre_annexe_PNJ_tableaux_lois.md` : reserve exploitable pour les noms, tableaux d'indices, dialogues-types et codex pirate.
- `docs/quests/quest_s3_5_Par_l_Article_du_Sabre_dialogues.md` : dialogues jouables de `S3`, incluant le commanditaire, la cible, les confirmations et les fins.

## Scope
`S3` doit rester compatible avec du modding simple par fichiers plats uniquement.

Contraintes de scope :

- aucun fichier binaire modifie ;
- aucun nouvel asset 3D ou graphique obligatoire ;
- aucun nouveau lieu obligatoire ;
- pas de nouveau fichier sensible de type `quests.c`, `quests_check.c` ou `quests_reaction.c`;
- modifications a faire uniquement dans les fichiers plats existants ;
- encodage cible : Windows-1252, sans BOM, fins de ligne CRLF ;
- pas de guillemets typographiques ni de caractères hors CP1252.

Note de convention : l'identifiant demande est `S3`. La quête est de taille moyenne par sa mécanique, mais conserve l'identifiant `S3` pour rester cohérente avec la nomenclature de PJ.

## Availability
`S3` n'est pas disponible des le début du jeu. Dans le dépôt actif, la quête s'ouvre seulement après `blaze_from_prison_to_residence_complete`.

Condition cible :

- progression principale requise jusqu'à `blaze_from_prison_to_residence_complete`;
- aucun prérequis de réputation requis ;
- la quête ne doit pas interférer avec les premières quêtes principales avant ce seuil ;
- le spawn doit rester discret et facultatif.

## Coré Loop
La boucle technique cible est la suivante :

1. Un commanditaire apparait a la sortie d'une ville éligible.
2. Le joueur peut ignorer le commanditaire ou accepter le contrat.
3. Si le contrat est accepte, une cible est choisie et marquée comme innocente ou coupable.
4. Le joueur peut interroger plusieurs PNJ de la ville pour obtenir des indices.
5. Le joueur rencontre la cible.
6. Le joueur choisit entre :
   - assassiner la cible ;
   - innocenter la cible et la laisser partir.
7. Si la cible est assassinée, le joueur retourne voir le commanditaire.
8. Si la cible est innocentée, le joueur retourne voir le commanditaire, qui declenche un duel.
9. La quête se termine selon la vérité réelle et le choix du joueur.

## State Machine
État cible de la quête :

```text
Locked / Not started
   |
   v
Spawner eligible
   |
   v
Commanditaire spawned
   |
   v
Contract offered
   |
   +--> Refused permanently --> Closed
   |
   v
Contract accepted
   |
   v
Investigation open
   |
   +--> Target killed -------> Return to commanditaire
   |
   +--> Target released -----> Return to commanditaire for duel
                               |
                               v
                          Commanditaire killed
```

États de résolution :

```text
Target guilty + target killed
   => success by execution

Target innocent + target released + commanditaire killed
   => success by discernment

Target innocent + target killed
   => failure by murder

Target guilty + target released + commanditaire killed
   => failure by misplaced mercy
```

## Invariants
Les règles suivantes doivent toujours rester vraies :

- une seule instance `S3` peut être active à la fois ;
- un seul commanditaire `S3` peut exister à la fois ;
- une seule cible `S3` peut exister à la fois ;
- la vérité de la cible est tirée une seule fois a l'acceptation du contrat ;
- les indices des habitants ne doivent jamais modifier la vérité réelle ;
- la mort de la cible bloque définitivement l'option de libération ;
- la libération de la cible bloque définitivement l'option de meurtre de la cible ;
- la quête se termine après paiement du commanditaire ou mort du commanditaire ;
- tous les PNJ temporaires doivent être nettoyés à la fin ;
- aucun objet de quête ne doit rester dans l'inventaire si une version future en ajoute.

## Suggested Flags
Noms indicatifs a stabiliser pendant l'implémentation :

| Flag | Rôle |
|---|---|
| `pchar.quest_S3_status` | État global de la quête |
| `pchar.quest_S3_city` | Ville ou la quête a été lancée |
| `pchar.quest_S3_commanditaire_id` | Identifiant du commanditaire temporaire |
| `pchar.quest_S3_target_id` | Identifiant de la cible temporaire |
| `pchar.quest_S3_target_name` | Nom affiche de la cible |
| `pchar.quest_S3_target_gender` | Genre de la cible : `male` ou `female` |
| `pchar.quest_S3_target_truth` | Vérité réelle : `innocent` ou `guilty` |
| `pchar.quest_S3_reward_gold` | Somme promise par le commanditaire |
| `pchar.quest_S3_city_reward_gold` | Somme versée par la ville si le commanditaire était la vraie menace |
| `pchar.quest_S3_target_killed` | Marqueur cible tuée |
| `pchar.quest_S3_target_released` | Marqueur cible relâchée |
| `pchar.quest_S3_commanditaire_killed` | Marqueur commanditaire tue |
| `pchar.quest_S3_resolution` | Issue finale : `good_kill`, `good_release`, `bad_kill`, `bad_release` |
| `pchar.quest_S3_informant_*` | Mémoire des PNJ déjà interroges |

Valeurs conseillées pour `pchar.quest_S3_status`:

```text
not_started
spawned
offered
accepted
investigation
candidate_target_kill
candidate_target_release
target_killed
target_released
commanditaire_paid
commanditaire_duel
completed
closed
failed
```

## Spawn Rules
Le commanditaire apparait a une sortie de ville, pas au centre de la ville.

Règles cible :

- le spawn est possible des le début de jeu ;
- le spawn doit être aléatoire mais rare ;
- le spawn ne doit pas avoir lieu si `S3` est déjà active ;
- le spawn ne doit pas avoir lieu dans une ville hostile ou inaccessible ;
- le commanditaire doit rester dans une zone de sortie logique : porte, sortie de jungle, sortie de port ou zone extérieure proche ;
- le commanditaire doit disparaitre si la quête est refusée définitivement ou terminée.

Approche recommandée :

- choisir une ville éligible ;
- choisir le point de sortie associe a cette ville ;
- placer le commanditaire via un helper de placement existant ;
- conserver la ville dans `pchar.quest_S3_city` pour borner l'enquête.

## Target Sélection
Au moment ou le joueur accepte la mission :

1. choisir une cible temporaire ;
2. choisir son genre ;
3. choisir son nom affiche ;
4. choisir sa vérité réelle : `innocent` ou `guilty`;
5. choisir ou placer la cible dans la ville ou dans une zone proche ;
6. calculer la récompense du commanditaire.

Probabilité cible recommandée pour la première version :

```text
50% innocent
50% guilty
```

Déséquilibre de genre recommande, pour correspondre au jeu de base :

```text
5 cibles masculines pour 1 cible feminine environ
```

## Investigation System
Le joueur peut demander des informations a plusieurs types de PNJ de la ville. Chaque PNJ peut :

- répondre ;
- refuser de répondre ;
- demander un bakchich ;
- donner une information vraie ;
- donner une information fausse ;
- dire qu'il ne connait pas la cible.

La vérité réelle reste stockée dans `pchar.quest_S3_target_truth`. Les réponses des PNJ ne sont que des indices.

Table de probabilités issue de la conception précédente :

| Informateur | Chance de répondre | Fiabilité si réponse | Chance de bakchich | Note |
|---|---:|---:|---:|---|
| Prêtre | 60% | 100% | 0% | Dit toujours la vérité quand il répond |
| Gouverneur / maire | 80% | 75% | 90% | Information influencée par politique locale |
| Tavernier | 100% | 60% | 70% | Beaucoup de rumeurs, faible fiabilité |
| Marchand | 80% | 75% | 90% | Information intéressée |
| Marchand de bateaux | 60% | 50% | 50% | Information portuaire, souvent indirecte |
| Soldat | TBD | TBD | TBD | A stabiliser selon faisabilité technique |
| Soldat de prison | TBD | TBD | TBD | A stabiliser selon accès au PNJ prison |

Règle importante :

- le prêtre ne doit jamais donner une fausse accusation ou une fausse défense ;
- les autres PNJ peuvent se tromper ;
- un même PNJ ne devrait pas donner plusieurs indices contradictoires dans la même instance de quête.

## Informant Memory
Pour éviter l'abus ou les contradictions, chaque informateur interroge doit être marque.

Exemples de mémoire :

| Flag | Rôle |
|---|---|
| `pchar.quest_S3_informant_tavernier` | Tavernier déjà interroge |
| `pchar.quest_S3_informant_priest` | Prêtre déjà interroge |
| `pchar.quest_S3_informant_governor` | Gouverneur déjà interroge |
| `pchar.quest_S3_informant_merchant` | Marchand déjà interroge |
| `pchar.quest_S3_informant_shipyard` | Marchand de bateaux déjà interroge |
| `pchar.quest_S3_informant_soldier` | Soldat déjà interroge |
| `pchar.quest_S3_informant_prison_guard` | Soldat de prison déjà interroge |

Option simple :

- un PNJ donne au maximum une réponse par quête ;
- après réponse, il renvoie une phrase courte du type : il a déjà dit ce qu'il savait.

## Bribe System
Le bakchich doit rester simple.

Approche cible :

1. Le PNJ est sélectionne comme susceptible de demander un bakchich.
2. Le joueur peut payer ou refuser.
3. Si le joueur refuse, aucun indice n'est donne.
4. Si le joueur paie, le PNJ donne son indice.

Montants indicatifs :

```text
Bakchich faible  : 50 + player_level * 5
Bakchich moyen   : 100 + player_level * 10
Bakchich eleve   : 200 + player_level * 20
```

A stabiliser selon l'économie du jeu.

## Target Interaction
Quand le joueur parle a la cible, il doit pouvoir confirmer une intention mais aussi revenir a l'enquête.

Choix principaux :

- continuer l'enquête ;
- mettre la cible en garde ;
- déclarer la cible innocentée ;
- déclencher le combat contre la cible.

Règle de sécurité :

- avant de déclencher le combat ou la libération, proposer une confirmation dialogue ;
- la seconde option de confirmation doit permettre d'annuler et de revenir a l'état `investigation`.

États utiles :

```text
candidate_target_kill
candidate_target_release
```

Ces états évitent de faire avancer la quête trop vite sur une mauvaise ligne de dialogue.

## Commanditaire Return
Deux retours possibles vers le commanditaire :

### Cible assassinée
Le commanditaire valide le contrat et paie le joueur.

Issue réelle :

- si la cible était coupable : bonne résolution ;
- si la cible était innocente : mauvaise résolution.

### Cible libérée
Le commanditaire comprend que le joueur a refuse le contrat. Il declenche un duel.

Issue réelle :

- si la cible était innocente : bonne résolution après mort du commanditaire ;
- si la cible était coupable : mauvaise résolution après mort du commanditaire.

## Outcomes
### Good Kill
Condition :

```text
pchar.quest_S3_target_truth = "guilty"
pchar.quest_S3_target_killed = true
```

Effets :

- paiement par le commanditaire ;
- gain d'expérience important ;
- hausse modérée de réputation ;
- nettoyage des PNJ temporaires ;
- fin de quête.

### Bad Kill
Condition :

```text
pchar.quest_S3_target_truth = "innocent"
pchar.quest_S3_target_killed = true
```

Effets :

- paiement par le commanditaire ;
- gain d'expérience faible ;
- forte baisse de réputation ;
- conséquences commerciales possibles dans la ville ;
- nettoyage des PNJ temporaires ;
- fin de quête.

### Good Release
Condition :

```text
pchar.quest_S3_target_truth = "innocent"
pchar.quest_S3_target_released = true
pchar.quest_S3_commanditaire_killed = true
```

Effets :

- petite récompense de la ville ;
- gain d'expérience important ;
- hausse importante de réputation ;
- nettoyage des PNJ temporaires ;
- fin de quête.

### Bad Release
Condition :

```text
pchar.quest_S3_target_truth = "guilty"
pchar.quest_S3_target_released = true
pchar.quest_S3_commanditaire_killed = true
```

Effets :

- pas de paiement du commanditaire ;
- gain d'expérience faible ou nul ;
- baisse de réputation après résolution ;
- possibilité d'un message indiquant que la cible a continue ses méfaits ;
- nettoyage des PNJ temporaires ;
- fin de quête.

## Rewards
Récompenses indicatives :

| Issue | Or | Expérience | Réputation |
|---|---:|---:|---|
| Good Kill | `pchar.quest_S3_reward_gold` | Forte | + modère |
| Bad Kill | `pchar.quest_S3_reward_gold` | Faible | -- fort |
| Good Release | `pchar.quest_S3_city_reward_gold` | Forte | ++ fort |
| Bad Release | 0 | Faible ou 0 | - modère |

Formule indicative :

```text
pchar.quest_S3_reward_gold = 500 + player_level * 100
pchar.quest_S3_city_reward_gold = 250 + player_level * 50
```

Ces montants sont a ajuster selon l'économie du dépôt actif.

## Réputation And Merchant Restrictions
En cas de mauvaise résolution, la réputation du joueur baisse.

Cas concernes :

- tuer une cible innocente ;
- libérer une cible coupable et tuer le commanditaire qui cherchait réellement justice.

Conséquence commerciale optionnelle :

- les marchands de la ville deviennent plus froids ;
- certains objets peuvent être caches ;
- les prix peuvent augmenter ;
- la restriction peut être temporaire ou définitive selon faisabilité.

Pour une première implémentation, recommander une conséquence simple :

```text
pchar.quest_S3_city_bad_reputation = true
```

Puis brancher les restrictions marchandes plus tard si le système marchand le permet proprement.

## Questbook Entries
Le livre de quête doit contenir les étapes techniques suivantes.

Format cible :

```text
TEXT    1
Un individu peu frequentable m'a propose un contrat d'assassinat. La cible designee est [TARGET_NAME]. Avant de tirer ma lame, je devrais interroger les habitants de la ville.

TEXT    2
J'ai tue [TARGET_NAME]. Il me reste a retourner voir le commanditaire pour recevoir mon paiement.

TEXT    3
J'ai choisi de laisser partir [TARGET_NAME]. Si mes soupcons sont justes, le vrai danger est le commanditaire.

TEXT    4
Le commanditaire m'a paye pour le travail accompli. L'affaire est close, meme si le doute reste accroche a ma lame.

TEXT    5
Le commanditaire a tente de me faire payer ma clemence. Il est mort par le sabre qu'il voulait acheter.

TEXT    6
La ville semble reconnaissante. En eliminant cette crapule, j'ai peut-etre rendu plus de justice qu'un tribunal endormi.

TEXT    7
J'ai fait tuer un innocent. L'or pese lourd, mais pas autant que la honte.

TEXT    8
J'ai laisse filer une vraie menace. Les habitants risquent de se souvenir longtemps de mon erreur.
```

Les variables `[TARGET_NAME]` devront être remplacées ou contournées selon les capacités réelles du système de journal.

## Logging
Ajouter des traces pour faciliter le debug.

Jalons recommandes :

```text
S3 spawned
S3 contract accepted
S3 target generated
S3 informant answered
S3 target killed
S3 target released
S3 commanditaire paid
S3 commanditaire killed
S3 completed good_kill
S3 completed bad_kill
S3 completed good_release
S3 completed bad_release
```

Convention :

```c
Log_SetStringToLog("S3 ...");
```

## Cleanup
À la fin de la quête, nettoyer :

- commanditaire temporaire ;
- cible temporaire ;
- flags de combat temporaire ;
- éventuels locators ou groupes ennemis ;
- flags d'interaction actifs ;
- timer si une limite de temps est ajoutée plus tard.

Les flags d'historique peuvent rester si utiles :

- `pchar.quest_S3_completed`;
- `pchar.quest_S3_resolution`;
- éventuel flag de réputation locale.

## Time Limit
La version précédente évoquait un délai de deux jours. Pour la version cible actuelle, le délai est optionnel.

Recommandation :

- phase 1 : pas de limite de temps, pour réduire les risques techniques ;
- phase 2 : ajouter un délai de deux jours si la boucle est stable.

Si le délai est ajoute :

- il commence a l'acceptation du contrat ;
- il expire uniquement tant que la cible n'est ni tuée ni libérée ;
- a expiration, la cible ou le commanditaire peut disparaitre ;
- la quête doit alors se fermer proprement.

## Technical Anchors To Prepare

Fichiers probables a inspecter lors de l'implémentation :

- `PROGRAM/QUESTS/quests.c`
- `PROGRAM/QUESTS/quests_reaction.c`
- `PROGRAM/QUESTS/quests_check.c`
- `PROGRAM/Characters/*/init/TempQuestCharacters.c`
- `PROGRAM/DIALOGS/*`
- `RESOURCE/INI/TEXTS/FRENCH/QUESTBOOK/quests_texts.txt`

Principe d'intégration retenu :

- `PROGRAM/QUESTS/quests_reaction.c` doit rester le moins modifie possible ;
- la logique de réaction propre a `S3` doit être isolée dans un nouveau fichier dédie :
  - `PROGRAM/QUESTS/quests_reaction_s3.c`;
- ce fichier doit suivre le même principe que les fichiers de quêtes déjà isoles, par exemple :
  - `PROGRAM/QUESTS/quests_reaction_s1.c`;
- le branchement de `quests_reaction_s3.c` doit être déclare dans `PROGRAM/QUESTS/quests.c`, de la même manière que les autres fichiers de quêtes sépares ;
- `quests_reaction.c` ne doit recevoir que les appels ou ajouts strictement nécessaires au routage ;
- toute logique longue, spécifique a `S3`, doit être placée dans `quests_reaction_s3.c`.

Important :

- ne pas créer de nouveaux fichiers génériques nommes `quests.c`, `quests_check.c` ou `quests_reaction.c`;
- la création de `quests_reaction_s3.c` est autorisée et attendue ;
- travailler par ajouts marques ;
- isoler les modifications avec `// ajout PJ` et `// fin ajout PJ` lors de l'implémentation.

## Non Goals
Cette spec ne couvre pas encore :

- les dialogues complets du commanditaire ;
- les dialogues complets de la cible ;
- les dialogues complets des informateurs ;
- la liste finale des noms de cibles ;
- la liste finale des noms du commanditaire ;
- les textes définitifs du livre de quête ;
- l'équilibrage final des récompenses ;
- l'implémentation des restrictions marchandes ;
- la répétition ou non de `S3` après complétion.

## Open Décisions
Points a trancher avant implémentation :

1. `S3` est-elle unique ou répétable par ville ?
2. Le délai de deux jours est-il conserve en phase 1 ou repousse ?
3. Les soldats et soldats de prison sont-ils inclus dans la première version de l'enquête ?
4. Les restrictions marchandes sont-elles techniques en phase 1 ou seulement préparées par flag ?
5. La cible doit-elle être placée dans la ville, dans une maison, dans la taverne, ou dans une zone extérieure ?
6. Le commanditaire reapparait-il au même point après acceptation ou reste-t-il sur place ?
7. Faut-il une variante par ville ou une seule implémentation générique ?

## Recommended Phase 1
Pour réduire les risques, la première implémentation devrait viser :

- quête unique ;
- disponible seulement après `blaze_from_prison_to_residence_complete`;
- un commanditaire temporaire ;
- une cible temporaire ;
- vérité tirée a 50/50;
- enquête limitée a 5 informateurs : prêtre, gouverneur, tavernier, marchand, marchand de bateaux ;
- pas de timer ;
- pas encore de restriction marchande réelle ;
- réputation et récompenses branchées ;
- nettoyage propre en fin de quête.

Une fois cette boucle stable, ajouter :

- soldat ;
- soldat de prison ;
- délai de deux jours ;
- conséquences marchandes ;
- variantes par ville ;
- rejouabilite éventuelle.
