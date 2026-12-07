#pragma once 

// Déclaration anticipée
class Grille;
class RegleCalcul;
class Voisinage;

// Classe abstraite : définit comment calculer l'état suivant
// de toute la grille à partir de la grille actuelle, d'une règle et d'un voisinage.
class MiseAJourGrille {
    public:
        virtual ~MiseAJourGrille() = default;   // Destructeur virtuel obligatoire

// Calcule la grille 'suivante' à partir de 'actuelle'.
    // 'actuelle', 'regle' et 'voisinage' sont en lecture seule (const).
    // 'suivante' est modifiée sur place pour éviter de recréer une grille à chaque tour.
        virtual void mettreAJour(const Grille& actuelle, Grille& suivante, const RegleCalcul& regle, const Voisinage& voisinage) = 0;

};