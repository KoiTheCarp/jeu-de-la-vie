#include "BibliothequeMotifs.hpp"

void BibliothequeMotifs::ajouterMotif(sf::Keyboard::Key touche, const Motif& motif) {
        // insert_or_assign : ajoute la paire, ou remplace le motif si la touche existe déjà.
        // On n'utilise pas motifsParTouche_[touche] = motif : [] crée d'abord un Motif vide,
        // ce qui est impossible car Motif n'a pas de constructeur sans paramètre.
        motifsParTouche_.insert_or_assign(touche, motif);
}

const Motif* BibliothequeMotifs::motif(sf::Keyboard::Key touche) const {
        // find renvoie la position de la touche, ou end() si elle n'est pas dans la map.
        auto position = motifsParTouche_.find(touche);
        if (position == motifsParTouche_.end()) {
                return nullptr;
        }
        // position->second est le Motif ; & donne son adresse.
        return &position->second;
}
