#pragma once

#include <SFML/Graphics.hpp>        // Pour sf::RenderWindow et les types graphiques SFML
#include "Mode.hpp"                 // Hérite de la classe abstraite Mode
#include "BibliothequeMotifs.hpp"   // Membre motifs_

// Déclaration anticipée
class Grille;
class JeuDeLaVie;

// Mode d'exécution graphique basé sur SFML : affiche la grille en temps réel,
// gère les événements (fermeture, pause/vitesse, raccourcis motifs) et fait avancer le jeu.
class ModeGraphique : public Mode {
    public:

    // Constructeur avec délai par défaut entre deux pas de simulation
    // 'explicit' évite les conversions implicites accidentelles depuis un float.
        explicit ModeGraphique(float delaiSecondes = 0.2f);

        void lancer (JeuDeLaVie& jeu) override;     // Lance la boucle principale de la fenêtre SFML et pilote la simulation 'jeu'.

    private:

        void gererEvenements(sf::RenderWindow& fenetre, JeuDeLaVie& jeu);       // Traite les événements SFML (fermeture de fenêtre, touches clavier, souris pour placer un motif).

        void afficher(sf::RenderWindow& fenetre, const JeuDeLaVie& jeu);     // Dessine la grille et la barre d'infos dans la fenêtre SFML.

        void dessinerBarre(sf::RenderWindow& fenetre, const JeuDeLaVie& jeu);   // Barre du bas : itération, vivantes, vitesse, état, légende

        void avancer(JeuDeLaVie& jeu);      // Une itération + compteur d'itérations

        // Taille d'une case et position de la grille (en pixels), recalculées si la fenêtre change de taille
        void placerGrille(const sf::RenderWindow& fenetre, const Grille& grille);

        float delaiSecondes_;        // Intervalle de temps cible entre deux itérations
        BibliothequeMotifs motifs_;  // Bibliothèque associant une touche SFML à un Motif

        bool enPause_ = false;       // Espace : pause / reprise
        int iteration_ = 0;          // Nombre d'itérations affichées depuis le lancement
        float tailleCase_ = 10.f;    // Côté d'une case, en pixels
        sf::Vector2f origine_;       // Coin haut gauche de la grille, en pixels

        sf::Font police_;            // Police du texte de la barre
        bool policeChargee_ = false; // Si la police manque, on affiche la grille sans texte
};
