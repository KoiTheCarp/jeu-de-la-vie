#include "EtatMort.hpp"

bool EtatMort::estVivante() const {
        return false;
}

bool EtatMort::estModifiable() const {
        return true;
}

std::unique_ptr<EtatCellule> EtatMort::cloner() const {
        // Nouvel objet EtatMort, possédé par un unique_ptr (voir EtatVivant::cloner).
        return std::make_unique<EtatMort>();
}
