#pragma once
#include <string>

#include "Mode.hpp"

class JeuDeLaVie;   // déclaration anticipée : lancer ne reçoit le jeu que par référence

// Mode console : fait tourner le jeu sans fenêtre et écrit l'état de la grille
// à chaque itération dans un dossier « <nom_du_fichier>_out » (utilisé pour la correction).
// Hérite de Mode, comme ModeGraphique : main choisit le mode, puis appelle lancer()
// sans savoir lequel des deux il a entre les mains (polymorphisme).
class ModeConsole : public Mode {
private:
        // Dossier où sont écrits les fichiers des itérations.
        std::string dossierSortie_;

public:
        // explicit : interdit de convertir une chaîne en ModeConsole sans le vouloir
        // (ex. passer "sortie" là où le code attend un ModeConsole).
        // La chaîne est reçue par valeur puis déplacée dans l'attribut (voir le .cpp).
        explicit ModeConsole(std::string dossierSortie);

        // Fait avancer le jeu jusqu'à ce qu'il soit terminé et sauvegarde chaque itération.
        void lancer(JeuDeLaVie& jeu) override;
};
