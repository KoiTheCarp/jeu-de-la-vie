#include "JeuDeLaVie.hpp"
#include "Grille.hpp"
#include "MiseAJourGrille.hpp"
#include "RegleCalcul.hpp"
#include "Voisinage.hpp"
#include "Motif.hpp"
#include <utility>

// Constructeur : reçoit la grille initiale, les stratégies en std::unique_ptr et le max d'itérations
JeuDeLaVie::JeuDeLaVie(Grille initiale,
                       std::unique_ptr<RegleCalcul> regle,
                       std::unique_ptr<Voisinage> voisinage,
                       std::unique_ptr<MiseAJourGrille> miseAJour,
                       int iterationsMax)
        : actuelle_(initiale),      // copie de la grille initiale
          suivante_(std::move(initiale)),   // suivante_ part aussi de la grille initiale : les obstacles (jamais réécrits) y restent
        // transfère la propriété des pointeurs intelligents vers les attributs privés de JeuDeLaVie
          regle_(std::move(regle)),
          voisinage_(std::move(voisinage)),
          miseAJour_(std::move(miseAJour)),
          iterationsMax_(iterationsMax),
          iterationsCourante_(0) {}

// Calcule une itération complète et fait avancer la grille courante.
// Renvoie false si la partie était déjà finie (rien n'est calculé).
bool JeuDeLaVie::avancer() {
    // Vérifie que les stratégies sont bien présentes et que la partie n'est pas finie
    if (!miseAJour_ || !regle_ || !voisinage_ || estTerminer()) {
        return false;
    }

    // Calcule l'état suivant dans suivante_ à partir de actuelle_
    miseAJour_->mettreAJour(actuelle_, suivante_, *regle_, *voisinage_);

    std::swap(actuelle_, suivante_);    // actuelle_ devient la nouvelle grille, suivante_ garde l'ancienne
    ++iterationsCourante_;              // suivante_ pourra être réutilisée au prochain tour sans réallocation.
    return true;
}

// Fini si on a atteint le max d'itérations, ou si la grille n'a pas changé au dernier tour
// (après l'échange, suivante_ contient la grille d'avant).
bool JeuDeLaVie::estTerminer() const {
    if (iterationsCourante_ >= iterationsMax_) {
        return true;
    }
    return iterationsCourante_ > 0 && actuelle_.estEgale(suivante_);
}

// Applique un motif sur la grille courante à la position
void JeuDeLaVie::appliquerMotif(const Motif& motif, int ligne, int colonne) {
    actuelle_.appliquerMotif(motif, ligne, colonne);
}

// Permet l'affichage ou l'inspection sans autoriser de modification directe
const Grille& JeuDeLaVie::grille() const {
    return actuelle_;
}
