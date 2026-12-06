#include "JeuuDeLaVie.hpp"
#include "Grille.hpp"
#include "MiseAJourGrille.hpp"
#include "RegleCalcul.hpp"
#include "Voisinage.hpp"
#include "Mode.hpp"
#include "Motif.hpp"
#include <utility> 

// Constructeur : reçoit la grille initiale et les stratégies en std::unique_ptr
JeuDeLaVie:: JeuDeLaVie(Grille grilleInitiale,
                        std::unique_ptr<MiseAJourGrille> miseAJour,
                        std::unique_ptr<RegleCalcul> regle,
                        std::unique_ptr<Voisinage> voisinage)
        :grilleCourante_(std::move(grilleInitiale)),        //déplace grilleInitiale vers grilleCourante_ sans la copier.
         grilleSuivante_(grilleCourante_.nbLignes(), grilleCourante_.nbColonnes()),     //initialise grilleSuivante_ avec exactement les mêmes dimensions que grilleCourante_.
        //ransfère la propriété des pointeurs intelligents vers les attributs privés de JeuDeLaVie
         miseAJour_(std::move(miseAJour)),
         regle_(std::move(regle)),
         voisinage_(std::move(voisinage)),
         generation_(0) {}

// Calcule une itération complète et fait avancer la grille courante.
void JeuDeLaVie::etape() {
    // Vérifie que les stratégies sont bien présentes avant de calculer
    if (!miseAJour_ || !regle_ || !voisinage_) {
        return;
    }

    // Calcule l'état suivant dans grilleSuivante_ à partir de grilleCourante_
    miseAJour_->mettreAJour(grilleCourante_, grilleSuivante_, *regle_, *voisinage_);
   
    std::swap(grilleCourante_, grilleSuivante_);        // Calcule l'état suivant dans grilleSuivante_ à partir de grilleCourante_
    ++generation_;                                      // et grilleSuivante_ pourra être réutilisée au prochain tour sans réallocation.
}
// Exécute un nombre fixe d'étapes
void JeuDeLaVie::executerIterations(int nbIterations) {
    for (int i = 0; i < nbIterations; ++i) {
        etape();
    }

}

// Lance le mode d'exécution choisi
void JeuDeLaVie::lancer(Mode& mode) {
    mode.lancer(*this);
}

// Applique un motif sur la grille courante à la position
void JeuDeLaVie::appliquerMotif(const Motif& motif, int ligne, int colonne) {
    grilleCourante_.appliquerMotif(Motif, ligne, colonne); 
}

// Permet l'affichage ou l'inspection sans autoriser de modification directe
const Grille& JeuDeLaVie::grille() const {
    return grilleCourante_;
}

//renvoie le numéro de génération
int JeuDeLaVie::generation() const{
    return generation_;
}