#include "EtatVivant.hpp"

// « EtatVivant:: » devant le nom : on écrit le corps d'une méthode déclarée
// dans la classe EtatVivant (dans EtatVivant.hpp).

bool EtatVivant::estVivante() const {
        return true;
}

bool EtatVivant::estModifiable() const {
        return true;
}

std::unique_ptr<EtatCellule> EtatVivant::cloner() const {
        // make_unique<EtatVivant>() fait « new EtatVivant() » et range l'adresse
        // dans un unique_ptr. Le unique_ptr<EtatVivant> se convertit tout seul
        // en unique_ptr<EtatCellule>, parce qu'un EtatVivant EST un EtatCellule.
        return std::make_unique<EtatVivant>();
}
