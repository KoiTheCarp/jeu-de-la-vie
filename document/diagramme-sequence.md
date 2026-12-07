# Diagramme de séquence — mode console

Construit à partir du diagramme de classes (`document/diagramme-classes.md`) : mêmes classes, mêmes méthodes, mêmes attributs.

Scénario : le programme est lancé en mode console avec le chemin d'un fichier de grille. Il lit la grille, monte le jeu, puis enregistre chaque itération jusqu'à ce que le jeu soit terminé.

```mermaid
sequenceDiagram
    autonumber
    actor Utilisateur
    participant main
    participant fichier as fichier : FichierGrille
    participant mode as mode : ModeConsole
    participant jeu as jeu : JeuDeLaVie
    participant miseAJour as miseAJour_ : MiseAJourSequentielle
    participant actuelle as actuelle_ : Grille
    participant cellule as cellule : Cellule
    participant voisinage as voisinage_ : VoisinageBorne
    participant regle as regle_ : RegleConway
    participant suivante as suivante_ : Grille

    Utilisateur->>main: lancement (chemin du fichier, mode console)

    Note over main,actuelle: Lecture du fichier
    main->>fichier: charger(chemin)
    fichier->>actuelle: Grille(nbLignes, nbColonnes)
    loop pour chaque case du fichier
        fichier->>actuelle: changerEtatCellule(ligne, colonne, etat)
        Note right of actuelle: 0 = EtatMort, 1 = EtatVivant<br/>bonus : 2 = EtatObstacleMort, 3 = EtatObstacleVivant
    end
    fichier-->>main: Grille

    Note over main,jeu: Assemblage
    main->>jeu: JeuDeLaVie(initiale, RegleConway, VoisinageBorne, MiseAJourSequentielle, iterationsMax)
    Note right of jeu: la grille initiale devient actuelle_
    main->>mode: ModeConsole(dossierSortie)
    main->>mode: lancer(jeu)
    Note over main,mode: lancer() est virtuelle dans Mode :<br/>c'est celle de ModeConsole qui s'exécute

    loop tant que !jeu.estTerminer()
        mode->>jeu: avancer()
        jeu->>miseAJour: mettreAJour(actuelle_, suivante_, *regle_, *voisinage_)

        loop pour chaque cellule (ligne, colonne)
            miseAJour->>actuelle: cellule(ligne, colonne)
            actuelle-->>miseAJour: const Cellule&
            miseAJour->>cellule: estModifiable()
            alt cellule modifiable (vivante ou morte)
                miseAJour->>voisinage: compterVoisinesVivantes(actuelle, ligne, colonne)
                voisinage->>actuelle: cellule(...).estVivante() pour les 8 voisines
                voisinage-->>miseAJour: nombre de voisines vivantes
                miseAJour->>cellule: estVivante()
                miseAJour->>regle: calculerEtatSuivant(estVivante, voisinesVivantes)
                regle-->>miseAJour: unique_ptr<EtatCellule>
                miseAJour->>suivante: changerEtatCellule(ligne, colonne, etat)
            else obstacle (bonus)
                Note over miseAJour,suivante: rien à faire : suivante_ a déjà l'obstacle au même endroit<br/>(les deux grilles partent de la même grille initiale et un obstacle ne change jamais)
            end
        end

        jeu->>actuelle: estEgale(suivante_)
        actuelle-->>jeu: grille stable ou non
        jeu->>jeu: échanger actuelle_ et suivante_, ++iterationCourante_
        jeu-->>mode: bool

        mode->>jeu: grille()
        jeu-->>mode: const Grille& (actuelle_)
        mode->>fichier: sauvegarderIteration(grille, dossierSortie_, iteration)
        Note right of fichier: même format que l'entrée,<br/>0 ou 1 selon estVivante()
    end

    mode-->>main: fin de lancer()
    main-->>Utilisateur: dossier <nom_du_fichier>_out rempli
```

## Ce qu'il faut retenir

- `estTerminer()` devient vrai quand `iterationCourante_` atteint `iterationsMax_` ou quand la grille est stable (`actuelle_.estEgale(suivante_)`).
- `avancer()` écrit dans `suivante_` sans toucher à `actuelle_`, puis échange les deux. Ainsi toutes les cellules sont calculées à partir de la même génération.
- Trois appels sont polymorphes : `mettreAJour`, `compterVoisinesVivantes` et `calculerEtatSuivant`. `JeuDeLaVie` ne connaît que les classes mères (`MiseAJourGrille`, `Voisinage`, `RegleCalcul`).
