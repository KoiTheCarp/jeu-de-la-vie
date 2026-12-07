#pragma once
#include <string>

#include "Grille.hpp"   // include : lancerTest reçoit des Grille par valeur

// Tests unitaires demandés par l'énoncé : vérifier l'état de la grille
// après un nombre donné d'itérations.
class TestsUnitaires {
public:
        // Fait tourner le jeu n itérations à partir de « initiale »,
        // puis compare le résultat avec « attendue ». Renvoie vrai si elles sont égales.
        // Les grilles sont reçues par valeur : le test travaille sur ses propres copies
        // et ne modifie pas celles de l'appelant.
        // Bonus : torique = voisinage torique au lieu de borné ;
        // parallele = mise à jour parallèle au lieu de séquentielle.
        // Valeurs par défaut : faux, donc lancerTest(a, b, n) teste le jeu de base.
        bool lancerTest(Grille initiale, Grille attendue, int n,
                        bool torique = false, bool parallele = false) const;

        // Lance tous les tests à partir des fichiers du dossier dossierTests
        // (clignotant, bloc, planeur, obstacles, torique, parallèle), affiche le résultat de chacun
        // et renvoie vrai si tous réussissent.
        bool lancerTousLesTests(const std::string& dossierTests) const;
};
