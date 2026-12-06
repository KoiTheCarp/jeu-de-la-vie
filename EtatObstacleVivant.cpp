#include "EtatObstacleVivant.hpp"

bool EtatObstacleVivant::estVivante() const {
        return true;
}

bool EtatObstacleVivant::estModifiable() const {
        return false;
}

std::unique_ptr<EtatCellule> EtatObstacleVivant::cloner() const {
        // Nouvel objet EtatObstacleVivant : la copie d'un obstacle reste un obstacle.
        return std::make_unique<EtatObstacleVivant>();
}
