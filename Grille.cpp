#include "Grille.hpp"   // Définition complète de Grille
#include "Cellule.hpp"  // Définition complète de Cellule
#include "Motif.hpp"    // Définition complète de Motif
#include "EtatVivant.hpp"   // Pour rendre vivantes les cellules d'un motif
#include <utility>      // Pour std::move

// Constructeur : initialise une grille
// remplie de Cellule construites par défaut
Grille::Grille(int nbLignes, int nbColonnes)
    : nbLignes_(nbLignes),
      nbColonnes_(nbColonnes),
      cellules_(nbLignes, std::vector<Cellule>(nbColonnes)) {}  //construit le tableau 2D

// Constructeur de copie : copie les dimensions et chaque cellule (Cellule clone son état)
Grille::Grille(const Grille& autre)
    : nbLignes_(autre.nbLignes_),
      nbColonnes_(autre.nbColonnes_),
      cellules_(autre.cellules_) {}

// Affectation par copie : même chose sur une grille qui existe déjà
Grille& Grille::operator=(const Grille& autre) {
    if (this != &autre) {
        nbLignes_ = autre.nbLignes_;
        nbColonnes_ = autre.nbColonnes_;
        cellules_ = autre.cellules_;
    }
    return *this;
}

int Grille::nbLignes() const{       //renvoie le nombre de lignes
    return nbLignes_;
}

int Grille::nbColonnes() const{     //renvoie le nombre de colonnes
    return nbColonnes_;
}

// Accès en lecture seule à une cellule : vérifie les bornes pour éviter un dépassement mémoire silencieux
const Cellule& Grille::cellule(int ligne, int colonne) const{
    return cellules_.at(ligne).at(colonne);
}

// Remplace l'état d'une cellule donnée en transférant la propriété du unique_ptr.
void Grille::changerEtatCellule(int ligne, int colonne, std::unique_ptr<EtatCellule> etat) {
    cellules_.at(ligne).at(colonne).changerEtat(std::move(etat));
}

// Copie les cellules non nulles d'un motif dans la grille à partir de (ligneHaut, colonneGauche),
// en ignorant les coordonnées qui sortent de la grille.
void Grille::appliquerMotif(const Motif& motif, int ligneHaut, int colonneGauche) {
    const auto& mat = motif.matrice();      //récupère une référence constante vers la matrice du motif sans la copier.
    for (std::size_t i=0; i< mat.size(); ++i) {         //parcourt les lignes du motif
        for(std::size_t j=0; j< mat[i].size(); ++j) {  //parcourt les colonnes du motif
            int r = ligneHaut + static_cast<int>(i);        //calcule la ligne cible
            int c = colonneGauche + static_cast<int>(j);    //calcule la colonne cible
            // une case du motif à 1 rend la cellule vivante, sauf si elle sort de la grille ou si c'est un obstacle
            if (mat[i][j] != 0 && r >= 0 && r < nbLignes_ && c >= 0 && c < nbColonnes_
                    && cellule(r, c).estModifiable()) {
                changerEtatCellule(r, c, std::make_unique<EtatVivant>());
            }
        }
    }
}

// Compare deux grilles cellule par cellule (dimensions et état vivant/mort).
bool Grille::estEgale(const Grille& autre) const {

    //si les dimensions diffèrent, les grilles ne peuvent pas être égales,
    //on sort immédiatement avec false.
    if (nbLignes_ != autre.nbLignes_ || nbColonnes_ != autre.nbColonnes_) {
        return false;
    }
    // parcourent toutes les coordonnées de la grille 
    // si une cellule n'as pas le même statut alors renvoie false 
    for (int i = 0; i < nbLignes_; ++i) {
        for (int j = 0; j < nbColonnes_; ++j) {
            if (cellule(i, j).estVivante() != autre.cellule(i, j).estVivante()) {
                return false;
            }
        }
    }
    return true;
}