#pragma once 

#include "Voisinage.hpp"        // Hérite de l'interface abstraite Voisinage

class Grille;       // Déclaration anticipée

// Stratégie de voisinage torique : les bords opposés se rejoignent
class VoisinageTorique : public Voisinage {
    public: 
        VoisinageTorique() = default;       // Constructeur par défaut

        // Redéfinit le comptage des voisines vivantes en faisant reboucler les indices hors limites.
        int compterVoisinesVivantes(const Grille& grille, int ligne, int colonne) const override;
 
};