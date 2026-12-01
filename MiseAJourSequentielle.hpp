#pragma once 

#include "MiseAJourGrille.hpp"  // Hérite de MiseAJourGrille

// Déclaration anticipée
class Grille;
class RegleCalcul;
class Voisinage;

// Stratégie de mise à jour classique sur un seul thread : parcourt les cellules
// de 'actuelle' les unes après les autres et écrit le nouvel état dans 'suivante'.
class MiseAJourSequentielle : public MiseAJourGrille {
    public:
        MiseAJourSequentielle() = default;  // Constructeur par défaut

        // Redéfinit la méthode virtuelle pure de MiseAJourGrille.
        void mettreAJour(const Grille& actuelle, Grille& suivante, const RegleCalcul& regle, const Voisinage& voisinage) override;


};