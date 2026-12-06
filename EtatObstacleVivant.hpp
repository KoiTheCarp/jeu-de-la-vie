#pragma once
#include <memory>

#include "EtatCellule.hpp"

// Bonus : obstacle vivant. La cellule est vivante et le reste pour toujours,
// quelles que soient ses voisines. Elle compte comme une voisine vivante pour les autres.
// Même structure qu'EtatVivant : seule la réponse d'estModifiable() change.
class EtatObstacleVivant : public EtatCellule {
public:
        // Répond vrai : l'obstacle est vivant.
        bool estVivante() const override;

        // Répond faux : un obstacle ne change jamais d'état.
        // La mise à jour de la grille teste cette méthode avant d'appliquer la règle.
        bool estModifiable() const override;

        // Fabrique un nouvel EtatObstacleVivant identique. Utilisé quand on copie une Cellule.
        std::unique_ptr<EtatCellule> cloner() const override;
};
