# Diagramme de séquence : mode console

Scénario : le programme est lancé en mode console avec le chemin d'un fichier de grille. Il crée le mode, lit la grille, monte le jeu, puis enregistre chaque itération jusqu'à ce que le jeu soit terminé.

```mermaid
sequenceDiagram
    autonumber
    actor Utilisateur
    participant main
    participant mode as mode : ModeConsole
    participant fichier as fichier : FichierGrille
    participant jeu as jeu : JeuDeLaVie
    participant miseAJour as miseAJour_ : MiseAJourSequentielle
    participant actuelle as actuelle_ : Grille
    participant cellule as cellule : Cellule
    participant voisinage as voisinage_ : VoisinageBorne
    participant regle as regle_ : RegleConway
    participant suivante as suivante_ : Grille

    Utilisateur->>main: ./main fichier.txt console n

    Note over main,mode: Choix du mode et des stratégies
    main->>mode: ModeConsole(dossierSortie)
    Note right of main: VoisinageBorne et MiseAJourSequentielle<br/>(sans --torique ni --parallele)

    Note over main,actuelle: Lecture du fichier
    main->>fichier: charger(chemin)
    fichier->>actuelle: Grille(nbLignes, nbColonnes)
    loop pour chaque case dont la valeur n'est pas 0
        fichier->>actuelle: changerEtatCellule(ligne, colonne, etat)
        Note right of actuelle: 1 = EtatVivant<br/>bonus : 2 = EtatObstacleMort, 3 = EtatObstacleVivant
    end
    fichier-->>main: Grille

    Note over main,jeu: Assemblage
    main->>jeu: JeuDeLaVie(grille, RegleConway, VoisinageBorne, MiseAJourSequentielle, n)
    Note right of jeu: actuelle_ et suivante_ partent<br/>toutes les deux de la grille lue
    main->>mode: lancer(jeu)
    Note over main,mode: lancer() est virtuelle dans Mode :<br/>c'est celle de ModeConsole qui s'exécute

    mode->>jeu: grille()
    jeu-->>mode: const Grille& (actuelle_)
    mode->>fichier: sauvegarderIteration(grille, dossierSortie_, 0)

    loop tant que estTerminer() renvoie false
        mode->>jeu: estTerminer()
        jeu->>actuelle: estEgale(suivante_)
        actuelle-->>jeu: bool
        jeu-->>mode: bool (max atteint ou grille stable)

        mode->>jeu: avancer()
        jeu->>jeu: estTerminer() (sécurité : ne rien calculer si fini)
        jeu->>miseAJour: mettreAJour(actuelle_, suivante_, *regle_, *voisinage_)

        loop pour chaque cellule (ligne, colonne)
            miseAJour->>actuelle: cellule(ligne, colonne)
            actuelle-->>miseAJour: const Cellule&
            miseAJour->>cellule: estVivante()
            miseAJour->>cellule: estModifiable()
            alt cellule modifiable (vivante ou morte)
                miseAJour->>voisinage: compterVoisinesVivantes(actuelle, ligne, colonne)
                voisinage->>actuelle: cellule(...).estVivante() pour les 8 voisines
                voisinage-->>miseAJour: nombre de voisines vivantes
                miseAJour->>regle: calculerEtatSuivant(estVivante, voisinesVivantes)
                regle-->>miseAJour: unique_ptr<EtatCellule>
                miseAJour->>suivante: changerEtatCellule(ligne, colonne, etat)
            else obstacle (bonus)
                Note over miseAJour,suivante: rien à faire : suivante_ a déjà l'obstacle au même endroit
            end
        end

        jeu->>jeu: échanger actuelle_ et suivante_, ++iterationsCourante_
        jeu-->>mode: true

        mode->>jeu: grille()
        jeu-->>mode: const Grille& (actuelle_)
        mode->>fichier: sauvegarderIteration(grille, dossierSortie_, iteration)
        Note right of fichier: même format que l'entrée,<br/>0 ou 1 selon estVivante()
    end

    mode-->>Utilisateur: « n itération(s) écrite(s) dans ..._out »
    mode-->>main: fin de lancer()
```

## Ce qu'il faut retenir

- `estTerminer()` devient vrai quand `iterationsCourante_` atteint `iterationsMax_` ou quand la grille est stable (`actuelle_.estEgale(suivante_)`).
- `avancer()` écrit dans `suivante_` sans toucher à `actuelle_`, puis échange les deux. Ainsi toutes les cellules sont calculées à partir de la même génération.
- Trois appels sont polymorphes : `mettreAJour`, `compterVoisinesVivantes` et `calculerEtatSuivant`. `JeuDeLaVie` ne connaît que les classes mères (`MiseAJourGrille`, `Voisinage`, `RegleCalcul`).
- `main` et `ModeConsole` utilisent chacun leur propre objet `FichierGrille` ; le diagramme les montre sur une seule ligne de vie pour rester lisible.
