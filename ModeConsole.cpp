#include "ModeConsole.hpp"

#include <iostream>   // std::cout
#include <utility>    // std::move

#include "FichierGrille.hpp"
#include "JeuDeLaVie.hpp"   // ici on appelle des méthodes du jeu : il faut la définition complète

// std::move : la chaîne reçue est déplacée dans l'attribut au lieu d'être copiée une 2e fois.
ModeConsole::ModeConsole(std::string dossierSortie) : dossierSortie_(std::move(dossierSortie)) {
}

void ModeConsole::lancer(JeuDeLaVie& jeu) {
        FichierGrille fichier;

        // Itération 0 = l'état de départ, pour pouvoir comparer avec la suite.
        int iteration = 0;
        fichier.sauvegarderIteration(jeu.grille(), dossierSortie_, iteration);

        // Le jeu décide lui-même quand il s'arrête : nombre maximal d'itérations atteint
        // ou grille qui n'évolue plus. Le mode ne fait que le faire avancer et écrire.
        while (!jeu.estTerminer()) {
                jeu.avancer();
                ++iteration;
                fichier.sauvegarderIteration(jeu.grille(), dossierSortie_, iteration);
        }

        std::cout << iteration << " itération(s) écrite(s) dans " << dossierSortie_ << '\n';
}
