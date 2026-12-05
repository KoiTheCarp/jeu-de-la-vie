#pragma once
#include <memory>

#include "RegleCalcul.hpp"

// Les règles de Conway :
// - une cellule morte avec exactement 3 voisines vivantes naît ;
// - une cellule vivante avec 2 ou 3 voisines vivantes survit, sinon elle meurt.
// Elle hérite de RegleCalcul : pour changer les règles plus tard (consigne de l'énoncé),
// on écrit une autre classe fille, sans toucher au reste du programme.
class RegleConway : public RegleCalcul {
public:
        // Reçoit l'état actuel (vivante ou non) et le nombre de voisines vivantes,
        // renvoie le nouvel état de la cellule (un EtatVivant ou un EtatMort).
        // const : appliquer la règle ne modifie pas la règle.
        std::unique_ptr<EtatCellule> calculerEtatSuivant(bool estVivante, int voisinesVivantes) const override;
};
