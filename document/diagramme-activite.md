# Diagramme d'activité — exécution du programme

Construit à partir du diagramme de classes (`document/diagramme-classes.md`) et de l'énoncé : du lancement à la fin du programme, en mode console et en mode graphique. Le détail d'une itération (`avancer()`) est en bas.

```mermaid
flowchart TD
    debut((●)) --> args["Lire les arguments :<br/>chemin du fichier, mode"]
    args --> charger["FichierGrille.charger(chemin)"]
    charger --> valide{"fichier lisible<br/>et valide ?"}
    valide -- non --> erreur["Afficher l'erreur"] --> finErr((◉))
    valide -- oui --> monter["Créer JeuDeLaVie :<br/>grille initiale, RegleConway,<br/>VoisinageBorne ou VoisinageTorique (--torique),<br/>MiseAJourSequentielle ou MiseAJourParallele (--parallele),<br/>iterationsMax"]
    monter --> mode{"mode ?"}

    mode -- console --> console["ModeConsole(dossierSortie)<br/>lancer(jeu)"]
    console --> termC{"jeu.estTerminer() ?"}
    termC -- non --> avancerC["jeu.avancer()"]
    avancerC --> sauver["FichierGrille.sauvegarderIteration<br/>(jeu.grille(), dossierSortie_, iteration)"]
    sauver --> termC
    termC -- oui --> fin((◉))

    mode -- graphique --> graphique["ModeGraphique<br/>lancer(jeu) : ouvrir la fenêtre"]
    graphique --> ouverte{"fenêtre ouverte ?"}
    ouverte -- non --> fin
    ouverte -- oui --> evts["gererEvenements(fenetre, jeu)"]
    evts --> touche{"touche liée<br/>à un motif ? (bonus)"}
    touche -- oui --> motif["motifs_.motif(touche)<br/>jeu.appliquerMotif(motif, ligne, colonne)"] --> delai
    touche -- non --> delai{"delaiSecondes_ écoulé<br/>et !jeu.estTerminer() ?"}
    delai -- oui --> avancerG["jeu.avancer()"] --> afficher
    delai -- non --> afficher["afficher(fenetre, jeu.grille())"]
    afficher --> ouverte

    subgraph avancer ["Détail de jeu.avancer()"]
        direction TD
        a0((●)) --> a1{"reste une cellule<br/>à calculer ?"}
        a1 -- oui --> a2{"cellule.estModifiable() ?"}
        a2 -- oui --> a3["voisinage_.compterVoisinesVivantes<br/>(actuelle_, ligne, colonne)"]
        a3 --> a4["regle_.calculerEtatSuivant<br/>(estVivante, voisinesVivantes)"]
        a4 --> a5["suivante_.changerEtatCellule<br/>(ligne, colonne, etat)"]
        a2 -- "non (obstacle, bonus)" --> a6["ne rien changer :<br/>suivante_ a déjà l'obstacle"]
        a5 --> a1
        a6 --> a1
        a1 -- non --> a7["stable = actuelle_.estEgale(suivante_)"]
        a7 --> a8["échanger actuelle_ et suivante_<br/>++iterationCourante_"]
        a8 --> a9((◉))
    end
```

## Comment le lire

- `●` : début ; `◉` : fin. Losange : décision. Rectangle : action.
- `jeu.estTerminer()` est vrai quand `iterationCourante_` atteint `iterationsMax_` ou quand la grille est stable.
- En console, la boucle s'arrête seule. En graphique, elle s'arrête quand on ferme la fenêtre ; si le jeu est terminé, la grille reste affichée sans changer.
