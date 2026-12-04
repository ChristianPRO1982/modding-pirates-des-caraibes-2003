# B1.2b - La Lettre dérobée - Dialogues détailles

## Rôle du fichier

Ce document est une annexe de conception dédiée a `B1.2b`.

Il complete `docs/quests/quest_b1/quest_b1.2_4_La_Lettre_diplomatique_et_le_lieu_des_rituels_dialogues.md`, qui doit être lu comme la synthèse de `B1.2b`.

Le but ici n'est pas d'écrire un script final exhaustif, mais de verrouiller scène par scène :

- les objectifs narratifs ;
- le ton ;
- le sous-texte ;
- le déroule ;
- des propositions de répliques réutilisables plus tard.

## 1. Ouverture immédiate après B1.2a

### Objectifs

- fermer `B1.2a` et ouvrir `B1.2b` dans le même mouvement ;
- faire sentir que l'échec diplomatique laisse place a une enquête active ;
- éviter tout temps mort entre les deux sous-quêtes.

### Ton

- tendu ;
- direct ;
- sans cérémonie.

### Sous-texte

- la colère de Silehard ferme l'étape diplomatique ;
- l'enquête devient aussitôt prioritaire.

### Déroule

1. Le dernier dialogue de `B1.2a` fait comprendre que la lettre et le cadeau sont perdus.
2. Silehard ordonne immédiatement de retrouver la piste des voleurs.
3. `PJ_B1_2A` se ferme et `PJ_B1_2B` s'ouvre sur le même trigger.

## 2. Silehard - Relance d'enquête

### Objectifs

- donner a `B1.2b` son premier cap clair ;
- envoyer le joueur sur une piste de pays, pas encore de lieu exact ;
- maintenir l'ambiguïté politique de Silehard.

### Ton

- plus froid que furieux ;
- sec ;
- autoritaire ;
- contrôle.

### Sous-texte

- Silehard sait déjà qu'il cherche des adversaires plus structures qu'une simple bande de voleurs ;
- il ne donne pas encore `Isla Muelle`;
- il veut que le joueur se comporte comme un chasseur de traces.

### Déroule

1. Silehard ordonne une enquête discrète et rapide.
2. Il explique que la première clé est l'origine nationale des faux soldats.
3. Il invite le joueur a flairer les îles comme un limier.

### Propositions de répliques

**Silehard :**
"Les objets sont perdus, soit. Leur piste, elle, ne l'est pas encore."

**Silehard :**
"Je ne te demande pas de courir au hasard. Je te demande de flairer ces îles comme un limier."

**Joueur :**
"Vous voulez le pays avant les hommes."

**Silehard :**
"Exactement. Retrouve d'abord d'ou ils viennent. Le reste suivra."

**Réponses du joueur possibles :**
- "Je vais leur trouver un accent, puis un port."
- "Je suivrai la piste. Mais si vous me cachez encore quelque chose, cela me coutera du temps."

## 3. Malcolm

### Objectifs

- fournir une aide de secours explicite ;
- orienter clairement le joueur vers les habitants des villes ;
- respecter le rôle de PNJ de triche.

### Ton

- rapide ;
- pirate ;
- concret ;
- sans mystère.

### Sous-texte

- Malcolm ne cherche pas a préserver le flou narratif ;
- il dit directement ce qu'il faut faire.

### Propositions de répliques

**Malcolm :**
"Capt'aine, des expressions comme celles entendus, ça se trouve dans les rues des villes. Va parler aux habitants de chaque ville de ces maudites îles et reprenons la mer au plus vite."

**Réponses du joueur possibles :**
- "Pour une fois, tu vas droit au but."
- "Alors cap sur les rues, pas sur les forts."

## 4. Habitants de Douwesen

### Objectifs

- faire de `Douwesen` le coeur de l'enquête linguistique ;
- confirmer l'origine hollandaise des faux soldats ;
- renvoyer vers le Français mal habille comme seul vrai indice exploitable.

### Ton

- quotidien ;
- local ;
- parfois moqueur ;
- jamais savant.

### Sous-texte

- les habitants ne comprennent pas l'affaire politique ;
- ils reconnaissent simplement une tournure, un accent ou une expression.

### Mécanique retenue

Chaque témoin utilise aléatoirement une des trois expressions suivantes :

- "participer pour du lard et des haricots"
- "porter de l'eau a la mer"
- "Le singe est sorti de la manche"

Le flux de dialogue type doit être :

1. le PNJ emploie l'une de ces expressions ;
2. le joueur peut répondre a cote ou demander ce qu'elle veut dire ;
3. le PNJ explique rapidement ;
4. le joueur peut partir ou poser la vraie question sur les soldats anglais parlant trop bien hollandais ;
5. le PNJ confirme avoir vu de tels soldats ;
6. le PNJ ajoute qu'un Français mal habille les observait et posait des questions.

### Propositions de répliques

**Habitant :**
"Bah, tout ça, c'est participer pour du lard et des haricots."

**Réponses du joueur possibles :**
- "Tu parles toujours comme ça aux inconnus ?"
- "Qu'est-ce que cela veut dire, exactement ?"

**Habitant :**
"Que certains se fatiguent pour pas grand-chose. C'est une façon de parler, rien de plus."

**Joueur :**
"Justement. J'ai croise des soldats anglais qui parlaient d'une façon étrange. Tu en aurais vu de ce genre ?"

**Habitant :**
"Des soldats anglais qui parlaient trop bien hollandais ? Oui. Ils étaient presses, nerveux, et pas du coin."

**Habitant :**
"Un Français mal habille trainait pres d'eux. Lui aussi posait des questions. Étrange, non ?"

### Contraintes

- aucun habitant ne doit connaître `Isla Muelle`;
- aucun habitant ne doit parler de grotte ou de rite ;
- tous convergent seulement vers la piste du Français.

## 5. Retour a Falaise de Fleur - Gouverneur français

### Objectifs

- confirmer que le pouvoir français est déjà informe ;
- déléguer proprement la suite a l'espion ;
- garder la France observatrice, pas encore actrice.

### Ton

- digne ;
- bref ;
- maitrise ;
- diplomatique.

### Sous-texte

- le gouverneur français en sait assez pour ne pas être surpris ;
- il prefere que son espion parle.

### Propositions de répliques

**Gouverneur français :**
"Oui, je suis au courant de cette affaire. Et non, ce n'est pas moi qui vais vous en dire davantage."

**Joueur :**
"Vous avez donc déjà fait travailler vos gens."

**Gouverneur français :**
"Parlez a mon espion. Il est dans cette pièce. Il a vu plus que moi, et sans doute trop."

## 6. Espion français

### Objectifs

- faire du Français la vraie clé de transition entre `Douwesen` et `Isla Muelle`;
- jouer sur la reconnaissance du personnage sans ses haillons ;
- donner une piste maritime incomplète mais solide.

### Ton

- sec ;
- ironique ;
- plus raffine que lors de la première rencontre ;
- prudent.

### Sous-texte

- le joueur ne le reconnait pas tout de suite ;
- l'espion sait des choses, mais moins que Silehard sur la destination finale ;
- il connait le danger de la secte.

### Déroule

1. Le joueur se presente correctement.
2. Il remarque qu'il ne reconnait pas tout de suite l'homme sans ses haillons.
3. L'espion s'amuse brièvement de cela.
4. Il explique que les Hollandais ont pris la mer vers une île séparée a `Isla Muelle`.
5. Il ajoute qu'un rite de la secte de Shango doit s'y tenir.
6. Il ne donne ni nom de plage ni nom de grotte.

### Propositions de répliques

**Joueur :**
"Nous nous sommes déjà croises, et pourtant je vous reconnais a peine."

**Espion français :**
"Les haillons servent parfois mieux la France qu'un uniforme bien brosse."

**Espion français :**
"Je n'ai pas pu les suivre jusqu'au bout. Ils ont pris la mer vers une île séparée, du côté de `Isla Muelle`."

**Joueur :**
"Et vous ignorez ou ils ont débarque."

**Espion français :**
"J'ignore la plage. J'ignore leur dernier abri. Mais j'ai entendu parler d'un rite, et d'une secte dangereuse. Shango."

**Réponses du joueur possibles :**
- "C'est peu, mais c'est déjà assez pour relancer la piste."
- "Alors il faut que quelqu'un d'autre sache ou ils comptent frapper."

## 7. Retour a Silehard

### Objectifs

- faire de Silehard la source de la localisation finale ;
- lancer concrètement le voyage vers `Isla Muelle`;
- montrer qu'il sait plus de choses qu'il n'en avoue.

### Ton

- maitrise ;
- précis ;
- autoritaire ;
- moins colérique qu'en ouverture.

### Sous-texte

- Silehard possède un niveau d'information supérieur a celui de l'espion français ;
- il ne révèle pas comment il sait.

### Propositions de répliques

**Silehard :**
"`Isla Muelle` ne me surprend pas."

**Joueur :**
"Le Français n'a pu me donner ni plage, ni cache."

**Silehard :**
"Alors je vous donne ce qui manque. Ils débarqueront ou ils ont débarque a la `Cote eloignee`."

**Silehard :**
"Le rite se tient dans une grotte. Vous n'y allez pas pour parlementer, mais pour interrompre."

**Réponses du joueur possibles :**
- "Cette fois, j'ai une destination."
- "Vous en savez beaucoup pour un homme qui prétend attendre mes rapports."

## 8. Phase navale

### Objectifs

- verrouiller l'accès a la baie ;
- donner un vrai préalable militaire ;
- annoncer que le rite est protège.

### Ton

- martial ;
- sobre ;
- efficace.

### Paramètres retenus

- défense minimale : `1 fregate` et `1 corvette`;
- aucune entrée terrestre avant destruction complete ;
- la baie mené a `Cote eloignee`.

## 9. Grotte du rite

### Objectifs

- changer le registre de l'enquête vers le rituel ;
- révéler les faux soldats sous leur nouvelle apparence ;
- installer le `chef des pretres`.

### Ton

- occulte ;
- malsain ;
- théâtral sans tomber dans la caricature.

### Sous-texte

- les faux soldats étaient déjà engages dans quelque chose de plus profond qu'un simple vol ;
- ils ont change de rôle, pas d'obéissance.

### Déroule

1. Le joueur entre dans la grotte.
2. Le rite est interrompu.
3. Les faux soldats sont maintenant vêtus comme des prêtres de Shango.
4. Le `chef des pretres` prend la parole.

## 10. Explications des prêtres

### Objectifs

- donner une parole finale aux voleurs ;
- lier le vol et le rite sans localiser les objets ;
- distinguer ces hommes comme dissidents.

### Ton

- fanatique ;
- hostile ;
- sur de soi ;
- condamne.

### Sous-texte

- ils ne parleront pas assez pour sauver la piste diplomatique ;
- ils admettent le basculement rituel ;
- ils restent des dissidents, pas la totalité du réseau.

### Propositions de répliques

**Chef des prêtres :**
"Tu arrives tard, capitaine. Les soldats que tu as vus sont morts depuis longtemps. Il ne reste ici que des serviteurs de Shango."

**Joueur :**
"Serviteurs ou voleurs, cela revient au même tant que vous gardez ce qui ne vous appartient pas."

**Chef des prêtres :**
"Nous avons pris ce qu'il fallait prendre. Le reste ne te regarde plus."

**Chef des prêtres :**
"Le rite nous élevé. Les objets ne te seront pas rendus, pas plus que leur destination."

**Réponses du joueur possibles :**
- "Alors tu mourras sans autre aveu."
- "Vous avez vole pour trahir les vôtres autant que nous."

## 11. Combat final

### Objectifs

- rendre la conclusion irréversible ;
- supprimer toute possibilité d'interroger un survivant ;
- clore la piste locale sur un vide.

### Règles retenues

- combat obligatoire a l'épée ;
- tous les prêtres meurent ;
- aucun ne révèle l'emplacement des objets.

## 12. Retour chez Silehard

### Objectifs

- montrer une colère plus froide que dans `B1.2a`;
- faire le compte des morts ;
- expliquer que seuls les dissidents sont tombes ;
- montrer que Silehard estime avoir déjà repris la main politiquement ;
- lancer l'attente avant la guerre.

### Ton

- contrôle ;
- satisfait en partie ;
- opaque ;
- presque rassurant à la fin.

### Sous-texte

- Silehard obtient au moins l'élimination des dissidents ;
- la perte des objets n'est plus centrale selon lui ;
- il manigance déjà la suite sans tout dire.

### Déroule

1. Le joueur rapporte la destruction des prêtres.
2. Silehard compte les morts et y voit exactement les dissidents attendus.
3. Il affirme s'être renseigne de son cote.
4. Il juge que la perte des objets diplomatiques ne devrait plus être un problème majeur.
5. Il demande de patienter quelques semaines.
6. En runtime, un timer de `14 jours` prepare `B1.3`.

### Propositions de répliques

**Silehard :**
"Combien étaient-ils ?"

**Joueur :**
"Assez pour remplir cette grotte de cadavres. Pas assez pour sauver leur secret."

**Silehard :**
"Alors le compte est bon. Ce nombre correspond a celui des dissidents que je cherchais a faire tomber."

**Silehard :**
"Je me suis renseigne de mon cote. La perte des objets diplomatiques ne devrait plus être un problème."

**Joueur :**
"Vous parlez comme si la guerre était déjà en marche."

**Silehard :**
"Disons plutôt que j'ai encore quelques braises a souffler contre cet accord nauséabond."

**Silehard :**
"Malgré cet échec, vous avez bien servi. Soyez patient quelques semaines. Cela ne devrait plus tarder."

**Réponses du joueur possibles :**
- "J'attendrai. Mais je prefere toujours les mers aux salons."
- "Je saurai patienter, si la suite vaut vraiment ce détour."

## Sortie de quête

La fin de `B1.2b` doit laisser l'impression suivante :

- le joueur a elimine les dissidents sans retrouver les objets ;
- Silehard n'est plus désarme politiquement ;
- la guerre se prepare déjà en coulisse ;
- le joueur récupère quelques semaines de liberté apparente avant `B1.3`.
