#pragma once
#include <memory>

#include "EtatCellule.hpp"

// État d'une cellule morte. Même structure qu'EtatVivant : seules les réponses changent.
// C'est le polymorphisme : Cellule appelle etat_->estVivante() sans savoir
// si l'objet est un EtatVivant ou un EtatMort ; grâce à « virtual »,
// c'est la méthode de la vraie classe de l'objet qui s'exécute.
class EtatMort : public EtatCellule {
public:
        // Répond faux : la cellule est morte.
        bool estVivante() const override;

        // Répond vrai : une cellule morte normale peut changer d'état (naître).
        bool estModifiable() const override;

        // Fabrique un nouvel EtatMort identique. Utilisé quand on copie une Cellule.
        std::unique_ptr<EtatCellule> cloner() const override;
};
