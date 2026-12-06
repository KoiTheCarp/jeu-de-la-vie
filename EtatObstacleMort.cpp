#include "EtatObstacleMort.hpp"

bool EtatObstacleMort::estVivante() const {
        return false;
}

bool EtatObstacleMort::estModifiable() const {
        return false;
}

std::unique_ptr<EtatCellule> EtatObstacleMort::cloner() const {
        // Nouvel objet EtatObstacleMort : la copie d'un obstacle reste un obstacle.
        return std::make_unique<EtatObstacleMort>();
}
