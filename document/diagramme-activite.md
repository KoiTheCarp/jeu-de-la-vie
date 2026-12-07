# Diagramme d'activité : exécution du programme

Du lancement à la fin du programme, en quatre parties : `main`, les deux `lancer()` (console et graphique), la gestion des événements du mode graphique, et le calcul d'une itération (`avancer()` et `mettreAJour()`).

## 1. Programme principal (`main`)

```mermaid
flowchart TD
    d((●)) --> args["Lire les arguments<br/>(mettre de côté --torique et --parallele)"]
    args --> vide{"au moins un<br/>argument ?"}
    vide -- non --> usage["Afficher l'utilisation"] --> f1((◉))
    vide -- oui --> tests{"premier argument<br/>= --tests ?"}
    tests -- oui --> lt["TestsUnitaires<br/>lancerTousLesTests(dossier)"] --> f2((◉))
    tests -- non --> mode{"mode ?"}
    mode -- "console (défaut)" --> mc["Créer ModeConsole(dossierSortie)<br/>iterationsMax = n (100 par défaut)"]
    mode -- graphique --> mg["Créer ModeGraphique(délai)<br/>iterationsMax = pas de limite"]
    mode -- autre --> usage
    mc --> strat
    mg --> strat
    strat["Choisir VoisinageBorne ou VoisinageTorique (--torique)<br/>MiseAJourSequentielle ou MiseAJourParallele (--parallele)"]
    strat --> charger["FichierGrille.charger(chemin)"]
    charger --> valide{"fichier lisible<br/>et valide ?"}
    valide -- non --> err["Afficher l'erreur"] --> f3((◉))
    valide -- oui --> jeu["Créer JeuDeLaVie(grille, RegleConway,<br/>voisinage, miseAJour, iterationsMax)"]
    jeu --> lancer["mode->lancer(jeu)<br/>(version console ou graphique : polymorphisme)"]
    lancer --> f4((◉))
```

## 2. Boucle des modes : `ModeConsole::lancer` et `ModeGraphique::lancer`

```mermaid
flowchart TD
    subgraph C ["ModeConsole::lancer(jeu)"]
        direction TD
        c0((●)) --> c1["sauvegarderIteration(grille, 0)<br/>= grille de départ"]
        c1 --> c2{"jeu.estTerminer() ?"}
        c2 -- non --> c3["jeu.avancer()"] --> c4["++iteration<br/>sauvegarderIteration(grille, iteration)"] --> c2
        c2 -- oui --> c5["Afficher « n itération(s) écrite(s) »"] --> c6((◉))
    end
    subgraph G ["ModeGraphique::lancer(jeu)"]
        direction TD
        g0((●)) --> g1["Ouvrir la fenêtre 1000 × 750<br/>placerGrille()"]
        g1 --> g2{"fenêtre ouverte ?"}
        g2 -- oui --> g3["gererEvenements(fenetre, jeu)"]
        g3 --> g4{"pas en pause, délai écoulé<br/>et jeu non terminé ?"}
        g4 -- oui --> g5["avancer(jeu)<br/>relancer l'horloge"] --> g6
        g4 -- non --> g6["afficher(fenetre, jeu)<br/>grille + barre d'infos"]
        g6 --> g2
        g2 -- non --> g7((◉))
    end
```

## 3. Événements du mode graphique : `ModeGraphique::gererEvenements`

```mermaid
flowchart TD
    subgraph E ["ModeGraphique::gererEvenements : pour chaque événement en attente"]
        direction TD
        e0((●)) --> e1{"événement ?"}
        e1 -- "croix ou Échap" --> e2["Fermer la fenêtre"]
        e1 -- Espace --> e3["Pause / reprise"]
        e1 -- N --> e4["Une itération<br/>(si le jeu n'est pas terminé)"]
        e1 -- "Haut / Bas" --> e5["Délai ÷ 1,5 ou × 1,5<br/>(entre 0,01 s et 2 s)"]
        e1 -- "fenêtre redimensionnée" --> e6["placerGrille()"]
        e1 -- "G, C ou B (bonus)" --> e7{"souris dans<br/>la grille ?"}
        e7 -- oui --> e8["jeu.appliquerMotif(motif, ligne, colonne)"]
        e2 & e3 & e4 & e5 & e6 & e8 --> e9((◉))
        e7 -- non --> e9
    end
```

## 4. Une itération : `JeuDeLaVie::avancer` et `MiseAJourSequentielle::mettreAJour`

```mermaid
flowchart TD
    subgraph A ["JeuDeLaVie::avancer()"]
        direction TD
        a0((●)) --> a1{"jeu déjà terminé ?"}
        a1 -- oui --> a2["renvoyer false"] --> a9((◉))
        a1 -- non --> a3["miseAJour_->mettreAJour(actuelle_, suivante_, regle_, voisinage_)"]
        a3 --> a4["échanger actuelle_ et suivante_<br/>++iterationsCourante_"]
        a4 --> a5["renvoyer true"] --> a9
    end
    subgraph M ["MiseAJourSequentielle::mettreAJour : pour chaque cellule (ligne, colonne)"]
        direction TD
        m0((●)) --> m1{"reste une cellule ?"}
        m1 -- oui --> m2{"cellule modifiable ?"}
        m2 -- "non (obstacle, bonus)" --> m1
        m2 -- oui --> m3["voisinage.compterVoisinesVivantes(actuelle, ligne, colonne)"]
        m3 --> m4["regle.calculerEtatSuivant(estVivante, voisinesVivantes)"]
        m4 --> m5["suivante.changerEtatCellule(ligne, colonne, nouvelEtat)"] --> m1
        m1 -- non --> m6((◉))
    end
    a3 -. détail .-> M
```
