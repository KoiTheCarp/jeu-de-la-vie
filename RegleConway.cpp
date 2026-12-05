#include "RegleConway.hpp"

#include "EtatMort.hpp"
#include "EtatVivant.hpp"

std::unique_ptr<EtatCellule> RegleConway::calculerEtatSuivant(bool estVivante, int voisinesVivantes) const {
        // Cellule vivante : elle survit avec 2 ou 3 voisines, sinon elle meurt
        // (moins de 2 : isolement ; plus de 3 : surpopulation).
        if (estVivante) {
                if (voisinesVivantes == 2 || voisinesVivantes == 3) {
                        return std::make_unique<EtatVivant>();
                }
                return std::make_unique<EtatMort>();
        }

        // Cellule morte : elle naît avec exactement 3 voisines, sinon elle reste morte.
        if (voisinesVivantes == 3) {
                return std::make_unique<EtatVivant>();
        }
        return std::make_unique<EtatMort>();
}
