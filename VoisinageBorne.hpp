#pragma once 

#include "Voisinage.hpp"   // Hérite de la classe abstraite Voisinage

class Grille;   // Déclaration anticipée de Grille

class VoisinageBorne : public Voisinage{      // Stratégie de voisinage borné : seules les voisines situées à l'intérieur
    public:
        VoisinageBorne() = default;    // Constructeur par défaut

        int compterVoisinesVivantes(const Grille& grille, int ligne, int colonne) const override;    // 'override' garantit que la signature correspond bien à la méthode virtuelle de Voisinage.

};