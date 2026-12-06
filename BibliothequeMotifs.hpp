#pragma once
#include <map>

#include <SFML/Window/Keyboard.hpp>   // sf::Keyboard::Key, le type des touches du clavier SFML

#include "Motif.hpp"   // include et pas « class Motif; » : la map range des Motif par valeur

// Associe une touche du clavier à un motif (bonus : poser un motif en appuyant sur une touche).
// Utilisée par ModeGraphique : quand l'utilisateur appuie sur une touche,
// ModeGraphique demande le motif correspondant et l'applique sur la grille.
class BibliothequeMotifs {
private:
        // Dictionnaire touche -> motif. Une touche donne au plus un motif.
        std::map<sf::Keyboard::Key, Motif> motifsParTouche_;

public:
        // Range un motif sous une touche. Si la touche avait déjà un motif, il est remplacé.
        // const Motif& : on lit le motif sans le copier à l'appel (la map en garde sa propre copie).
        void ajouterMotif(sf::Keyboard::Key touche, const Motif& motif);

        // Renvoie l'adresse du motif rangé sous cette touche,
        // ou nullptr si aucune touche ne correspond (à tester avant de s'en servir).
        // const Motif* : on peut lire le motif, pas le modifier.
        const Motif* motif(sf::Keyboard::Key touche) const;
};
