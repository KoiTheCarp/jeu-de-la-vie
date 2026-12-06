#pragma once
#include <string>

#include "Grille.hpp"   // include et pas « class Grille; » : charger renvoie une Grille par valeur

// Lecture et écriture des grilles dans des fichiers texte.
// Format (le même en entrée et en sortie) :
//   première ligne : nombre de lignes, puis nombre de colonnes ;
//   ensuite la matrice : 0 = cellule morte, 1 = cellule vivante, séparés par des espaces.
// Exemple :
//   3 3
//   0 1 0
//   0 1 0
//   0 1 0
// Cette classe ne fait que des entrées/sorties : elle ne connaît pas les règles du jeu
// (une seule responsabilité, le S de SOLID).
class FichierGrille {
public:
        // Lit le fichier et construit la grille correspondante.
        // Lance une exception std::runtime_error, avec un message clair, si le fichier
        // n'existe pas, si la taille est invalide, s'il manque des valeurs
        // ou si une valeur n'est ni 0 ni 1.
        Grille charger(const std::string& chemin) const;

        // Écrit l'état de la grille dans le dossier dossierSortie (créé s'il n'existe pas),
        // dans le fichier « iteration_<numéro>.txt ».
        // Lance une exception std::runtime_error si l'écriture échoue.
        void sauvegarderIteration(const Grille& grille, const std::string& dossierSortie, int iteration) const;
};
