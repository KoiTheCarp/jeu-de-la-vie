#pragma once     // Évite d'inclure ce fichier plusieurs fois lors d'une même compilation

#include <memory>
#include <vector>
#include "Cellule.hpp"
#include "EtatCellule.hpp"
#include "Motif.hpp"

class Grille {
    public:

    //Constructeur 

        Grille(int nbLignes, int nbColonnes);   // Constructeur principal : crée une grille de (nbLignes x nbColonnes)


        Grille(const Grille& autre);   // Constructeur de copie : crée une nouvelle grille en clonant les états

        Grille& operator=(const Grille& autre);     // Affectation par copie : remplace le contenu de la grille existante
        Grille(Grille&& autre) noexcept = default;    // Constructeur de déplacement : transfère les ressources sans copier
        Grille& operator=(Grille&& autre) noexcept = default;  // Affectation par déplacement : transfère les ressources
        ~Grille() = default;                                 // Destructeur : libère automatiquement vector et unique_ptr

        int nbLignes() const;
        int nbCollones() const;

        const Cellule& cellule(int ligne, int colonne) const;    // Accès en lecture seule à une cellule (utilisé par Voisinage, MiseAJourGrille, affichage)
        void changerEtatCellule(int ligne, int colonne, std::unique_ptr<EtatCellule> etat);    // Prend la propriété exclusive (std::unique_ptr) du nouvel état de la cellule.

        void appliquerMotif (const Motif& motif , int ligneHaut, int colonneGauche);
        bool estEgale(const Grille& autre) const;    // Compare deux grilles (utile pour détecter si la simulation est stable / figée).

    private:
        int nbLinges_;
        int nbColonnes_;
        std::vector<std::vector<Cellule>> cellules_;    // Matrice 2D dynamique : cellules_[ligne][colonne]

        bool estDansLesBornes(int ligne, int colonne) const;

};


