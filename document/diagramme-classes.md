```mermaid
classDiagram
    direction TB

    class EtatCellule {
        <<abstraite>>
        +estVivante()* bool
        +estModifiable()* bool
        +cloner()* unique_ptr~EtatCellule~
    }

    class EtatVivant {
        +estVivante() bool
        +estModifiable() bool
        +cloner() unique_ptr~EtatCellule~
    }

    class EtatMort {
        +estVivante() bool
        +estModifiable() bool
        +cloner() unique_ptr~EtatCellule~
    }

    class EtatObstacleVivant {
        +estVivante() bool
        +estModifiable() bool
        +cloner() unique_ptr~EtatCellule~
    }

    class EtatObstacleMort {
        +estVivante() bool
        +estModifiable() bool
        +cloner() unique_ptr~EtatCellule~
    }

    EtatCellule <|-- EtatVivant
    EtatCellule <|-- EtatMort
    EtatCellule <|-- EtatObstacleVivant
    EtatCellule <|-- EtatObstacleMort

    class Cellule {
        -unique_ptr~EtatCellule~ etat_
        +Cellule()
        +Cellule(const Cellule& autre)
        +operator=(const Cellule& autre) Cellule&
        +estVivante() bool
        +estModifiable() bool
        +changerEtat(unique_ptr~EtatCellule~ etat) void
    }

    Cellule *-- EtatCellule : etat_

    class RegleCalcul {
        <<abstraite>>
        +calculerEtatSuivant(bool estVivante, int voisinesVivantes)* unique_ptr~EtatCellule~
    }

    class RegleConway {
        +calculerEtatSuivant(bool estVivante, int voisinesVivantes) unique_ptr~EtatCellule~
    }

    RegleCalcul <|-- RegleConway

    class Voisinage {
        <<abstraite>>
        +compterVoisinesVivantes(const Grille& grille, int ligne, int colonne)* int
    }

    class VoisinageBorne {
        +compterVoisinesVivantes(const Grille& grille, int ligne, int colonne) int
    }

    class VoisinageTorique {
        +compterVoisinesVivantes(const Grille& grille, int ligne, int colonne) int
    }

    Voisinage <|-- VoisinageBorne
    Voisinage <|-- VoisinageTorique

    class MiseAJourGrille {
        <<abstraite>>
        +mettreAJour(const Grille& actuelle, Grille& suivante, const RegleCalcul& regle, const Voisinage& voisinage)* void
    }

    class MiseAJourSequentielle {
        +mettreAJour(const Grille& actuelle, Grille& suivante, const RegleCalcul& regle, const Voisinage& voisinage) void
    }

    class MiseAJourParallele {
        -int nombreThreads_
        +MiseAJourParallele(int nombreThreads = 4)
        +mettreAJour(const Grille& actuelle, Grille& suivante, const RegleCalcul& regle, const Voisinage& voisinage) void
    }

    MiseAJourGrille <|-- MiseAJourSequentielle
    MiseAJourGrille <|-- MiseAJourParallele

    class Motif {
        -string nom_
        -int largeur_
        -int hauteur_
        -vector~vector~int~~ matrice_
        +Motif(const string& nom, const vector~vector~int~~& matrice)
        +nom() const string&
        +matrice() const vector~vector~int~~&
    }

    class BibliothequeMotifs {
        -map~sf::Keyboard::Key, Motif~ motifsParTouche_
        +ajouterMotif(sf::Keyboard::Key touche, const Motif& motif) void
        +motif(sf::Keyboard::Key touche) const Motif*
    }

    BibliothequeMotifs *-- "0..*" Motif : motifsParTouche_

    class Grille {
        -int nbLignes_
        -int nbColonnes_
        -vector~vector~Cellule~~ cellules_
        +Grille(int nbLignes, int nbColonnes)
        +Grille(const Grille& autre)
        +operator=(const Grille& autre) Grille&
        +nbLignes() int
        +nbColonnes() int
        +cellule(int ligne, int colonne) const Cellule&
        +changerEtatCellule(int ligne, int colonne, unique_ptr~EtatCellule~ etat) void
        +appliquerMotif(const Motif& motif, int ligneHaut, int colonneGauche) void
        +estEgale(const Grille& autre) const bool
        -estDansLesBornes(int ligne, int colonne) const bool
    }

    Grille *-- "1..*" Cellule : cellules_
    Grille ..> Motif : applique

    class FichierGrille {
        +charger(const string& chemin) Grille
        +sauvegarderIteration(const Grille& grille, const string& dossierSortie, int iteration) void
    }

    note for FichierGrille "Fichier : 0 = morte, 1 = vivante. Bonus : 2 = obstacle mort, 3 = obstacle vivant. En sortie, 0 ou 1 selon estVivante()."

    class JeuDeLaVie {
        -Grille actuelle_
        -Grille suivante_
        -unique_ptr~RegleCalcul~ regle_
        -unique_ptr~Voisinage~ voisinage_
        -unique_ptr~MiseAJourGrille~ miseAJour_
        -int iterationsMax_
        -int iterationsCourante_
        +JeuDeLaVie(Grille initiale, unique_ptr~RegleCalcul~ regle, unique_ptr~Voisinage~ voisinage, unique_ptr~MiseAJourGrille~ miseAJour, int iterationsMax)
        +avancer() bool
        +estTerminer() const bool
        +grille() const Grille&
        +appliquerMotif(const Motif& motif, int ligne, int colonne) void
    }

    note for JeuDeLaVie "grille() renvoie actuelle_. avancer() calcule suivante_ à partir de actuelle_, puis échange les deux. estTerminer() est vrai si iterationsCourante_ atteint iterationsMax_ ou si actuelle_.estEgale(suivante_)."

    JeuDeLaVie *-- "2" Grille : actuelle_, suivante_
    JeuDeLaVie *-- RegleCalcul : regle_
    JeuDeLaVie *-- Voisinage : voisinage_
    JeuDeLaVie *-- MiseAJourGrille : miseAJour_
    JeuDeLaVie ..> Motif : applique

    class Mode {
        <<abstraite>>
        +lancer(JeuDeLaVie& jeu)* void
    }

    Mode <|-- ModeConsole
    Mode <|-- ModeGraphique
    Mode ..> JeuDeLaVie : utilise

    class ModeConsole {
        -string dossierSortie_
        +ModeConsole(string dossierSortie)
        +lancer(JeuDeLaVie& jeu) void
    }

    note for ModeConsole "lancer() boucle tant que !jeu.estTerminer()"

    class ModeGraphique {
        -float delaiSecondes_
        -BibliothequeMotifs motifs_
        -bool enPause_
        -int iteration_
        -float tailleCase_
        -sf::Vector2f origine_
        -sf::Font police_
        -bool policeChargee_
        +ModeGraphique(float delaiSecondes = 0.2)
        +lancer(JeuDeLaVie& jeu) void
        -gererEvenements(sf::RenderWindow& fenetre, JeuDeLaVie& jeu) void
        -afficher(sf::RenderWindow& fenetre, const JeuDeLaVie& jeu) void
        -dessinerBarre(sf::RenderWindow& fenetre, const JeuDeLaVie& jeu) void
        -avancer(JeuDeLaVie& jeu) void
        -placerGrille(const sf::RenderWindow& fenetre, const Grille& grille) void
    }

    ModeGraphique *-- BibliothequeMotifs : motifs_
    ModeConsole ..> FichierGrille : utilise

    class TestsUnitaires {
        +lancerTest(Grille initiale, Grille attendue, int n, bool torique, bool parallele) bool
        +lancerTousLesTests(const string& dossierTests) bool
    }

    TestsUnitaires ..> JeuDeLaVie : utilise
    TestsUnitaires ..> Grille : utilise

```
