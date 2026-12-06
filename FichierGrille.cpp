#include "FichierGrille.hpp"

#include <filesystem>   // std::filesystem::create_directories, std::filesystem::path
#include <fstream>      // std::ifstream (lire un fichier), std::ofstream (écrire un fichier)
#include <memory>       // std::make_unique
#include <stdexcept>    // std::runtime_error

#include "EtatObstacleMort.hpp"
#include "EtatObstacleVivant.hpp"
#include "EtatVivant.hpp"

Grille FichierGrille::charger(const std::string& chemin) const {
        // Ouvre le fichier en lecture. Si l'ouverture échoue (fichier absent, mauvais chemin),
        // on arrête tout avec une exception : main l'attrape et affiche le message.
        std::ifstream fichier(chemin);
        if (!fichier) {
                throw std::runtime_error("Impossible d'ouvrir le fichier : " + chemin);
        }

        // Première ligne : la taille. « fichier >> x » lit le prochain nombre,
        // en sautant les espaces et les retours à la ligne.
        int nbLignes = 0;
        int nbColonnes = 0;
        if (!(fichier >> nbLignes >> nbColonnes) || nbLignes <= 0 || nbColonnes <= 0) {
                throw std::runtime_error("Taille de grille invalide sur la première ligne de " + chemin);
        }

        // Grille de la bonne taille. Toutes ses cellules sont mortes au départ
        // (le constructeur par défaut de Cellule les crée mortes).
        Grille grille(nbLignes, nbColonnes);

        // On lit la matrice case par case et on donne à chaque cellule l'état de son code :
        // 0 = morte, 1 = vivante, 2 = obstacle mort, 3 = obstacle vivant (bonus).
        for (int ligne = 0; ligne < nbLignes; ++ligne) {
                for (int colonne = 0; colonne < nbColonnes; ++colonne) {
                        int valeur = 0;
                        if (!(fichier >> valeur)) {
                                throw std::runtime_error("Il manque des valeurs dans " + chemin
                                        + " (ligne " + std::to_string(ligne + 1) + " de la matrice)");
                        }
                        if (valeur == 1) {
                                // Le nouvel état est transféré à la grille, qui le donne à la cellule.
                                grille.changerEtatCellule(ligne, colonne, std::make_unique<EtatVivant>());
                        } else if (valeur == 2) {
                                grille.changerEtatCellule(ligne, colonne, std::make_unique<EtatObstacleMort>());
                        } else if (valeur == 3) {
                                grille.changerEtatCellule(ligne, colonne, std::make_unique<EtatObstacleVivant>());
                        } else if (valeur != 0) {
                                throw std::runtime_error("Valeur " + std::to_string(valeur) + " invalide dans "
                                        + chemin + " : seuls 0, 1, 2 et 3 sont acceptés");
                        }
                        // valeur == 0 : rien à faire, la cellule est déjà morte.
                }
        }

        // Renvoyer la grille par valeur ne la copie pas inutilement :
        // le compilateur la construit directement chez l'appelant (ou la déplace).
        return grille;
}

void FichierGrille::sauvegarderIteration(const Grille& grille, const std::string& dossierSortie, int iteration) const {
        // Crée le dossier (et ses parents) s'il n'existe pas ; ne fait rien s'il existe déjà.
        std::filesystem::create_directories(dossierSortie);

        // Chemin du fichier : <dossierSortie>/iteration_<numéro>.txt
        // L'opérateur / de std::filesystem::path ajoute le séparateur de dossier.
        std::filesystem::path chemin = std::filesystem::path(dossierSortie)
                / ("iteration_" + std::to_string(iteration) + ".txt");

        std::ofstream fichier(chemin);
        if (!fichier) {
                throw std::runtime_error("Impossible d'écrire le fichier : " + chemin.string());
        }

        // Même format que l'entrée : la taille, puis la matrice de 0 et de 1.
        fichier << grille.nbLignes() << ' ' << grille.nbColonnes() << '\n';
        for (int ligne = 0; ligne < grille.nbLignes(); ++ligne) {
                for (int colonne = 0; colonne < grille.nbColonnes(); ++colonne) {
                        // Pas d'espace avant la première valeur de la ligne.
                        if (colonne > 0) {
                                fichier << ' ';
                        }
                        fichier << (grille.cellule(ligne, colonne).estVivante() ? 1 : 0);
                }
                fichier << '\n';
        }
}
