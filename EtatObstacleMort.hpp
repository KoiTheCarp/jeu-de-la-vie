#pragma once
#include <memory>

#include "EtatCellule.hpp"

// Bonus : obstacle mort. La cellule est morte et le reste pour toujours,
// même avec exactement 3 voisines vivantes. C'est un mur : rien ne peut y naître.
// Même structure qu'EtatMort : seule la réponse d'estModifiable() change.
class EtatObstacleMort : public EtatCellule {
public:
        // Répond faux : l'obstacle est mort.
        bool estVivante() const override;

        // Répond faux : un obstacle ne change jamais d'état.
        bool estModifiable() const override;

        // Fabrique un nouvel EtatObstacleMort identique. Utilisé quand on copie une Cellule.
        std::unique_ptr<EtatCellule> cloner() const override;
};
