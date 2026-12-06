#include "Motif.hpp"

// Un motif est un petit dessin de cellules (ex. planeur) qu'on peut poser sur la grille.
// matrice[ligne][colonne] vaut 1 pour une cellule vivante, 0 pour une morte.
// La hauteur est le nombre de lignes ; la largeur, le nombre de cases de la première ligne.
// Une matrice vide donne un motif de 0 x 0 (on ne lit pas matrice[0], qui n'existerait pas).
Motif::Motif(const std::string& nom, const std::vector<std::vector<int>>& matrice)
        : nom_(nom),
          largeur_(matrice.empty() ? 0 : static_cast<int>(matrice[0].size())),
          hauteur_(static_cast<int>(matrice.size())),
          matrice_(matrice) {
        // static_cast<int> : size() renvoie un entier non signé (size_t) ;
        // on le convertit explicitement en int pour éviter un avertissement.
}

// Les accesseurs renvoient une référence const : on lit l'attribut sans le copier
// et sans pouvoir le modifier.
const std::string& Motif::nom() const {
        return nom_;
}

const std::vector<std::vector<int>>& Motif::matrice() const {
        return matrice_;
}
