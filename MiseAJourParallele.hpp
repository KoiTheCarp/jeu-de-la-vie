#pragma once 

#include"MiseAJourGrille.hpp"

// Déclaration anticipée
class Grille; 
class RegleCalcul;
class Voisinage;

// Stratégie de mise à jour parallèle : répartit le calcul des lignes de la grille
// 'suivante' sur plusieurs threads pour accélérer les grandes grilles.
class MiseAJourParallele : public MiseAJourGrille {
    public:
        // Initialise le nombre de threads utilisés
        explicit MiseAJourParallele(int nombreThreads = 4);
        
        // Redéfinit la méthode virtuelle pure de MiseAJourGrille.
        void mettreAJour(const Grille& actuelle, Grille& suivante, const RegleCalcul& regle, const Voisinage& voisinage) override ;

    private:
        // Nombre de threads de calcul utilisés lors d'une mise à jour
        int nombreThreads_;

};