#include "Cellule.hpp"

#include <utility>   // std::move

#include "EtatMort.hpp"

// Constructeur par défaut : une cellule neuve est morte.
// La partie après « : » est la liste d'initialisation : elle remplit etat_
// au moment où la cellule est créée, avant le corps { }.
// Sans elle, etat_ vaudrait nullptr et estVivante() planterait.
Cellule::Cellule() : etat_(std::make_unique<EtatMort>()) {
}

// Constructeur de copie (« Cellule b = a; ») : b reçoit un NOUVEL état,
// identique à celui de a, fabriqué par cloner().
// On ne copie pas le unique_ptr de a : il n'y a qu'un possesseur par état.
// Grâce à « virtual », c'est le cloner() de la vraie classe (EtatVivant ou EtatMort)
// qui s'exécute, donc la copie a le bon type d'état.
Cellule::Cellule(const Cellule& autre) : etat_(autre.etat_->cloner()) {
}

// Affectation (« b = a; ») : b existe déjà, on remplace son état par un clone de celui de a.
// L'ancien état de b est détruit tout seul par le unique_ptr au moment où il reçoit le clone.
// « b = b; » marche aussi : le clone est fabriqué avant que l'ancien état soit détruit.
Cellule& Cellule::operator=(const Cellule& autre) {
        etat_ = autre.etat_->cloner();
        // « this » est l'adresse de b, « *this » est b lui-même.
        // On renvoie b pour permettre « c = b = a; ».
        return *this;
}

// La cellule ne décide pas : elle pose la question à son état (délégation).
bool Cellule::estVivante() const {
        return etat_->estVivante();
}

bool Cellule::estModifiable() const {
        return etat_->estModifiable();
}

// On reçoit un unique_ptr par valeur : l'appelant nous l'a transféré avec std::move.
// On le transfère à notre tour dans etat_ avec std::move (un unique_ptr ne se copie pas,
// il se déplace). L'ancien état est détruit automatiquement.
// Exemple d'appel : cellule.changerEtat(std::make_unique<EtatVivant>());
void Cellule::changerEtat(std::unique_ptr<EtatCellule> etat) {
        etat_ = std::move(etat);
}
