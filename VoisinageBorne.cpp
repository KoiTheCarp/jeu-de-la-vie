        #include "VoisinageBorne.hpp"
#include "Grille.hpp"
#include "Cellule.hpp"

int VoisinageBorne::compterVoisinesVivantes(const Grille& grille, int ligne, int colonne) const{
    int compteur = 0;       //initialise à 0 la variable qui comptera les voisines vivantes.
    const int nbLignes = grille.nbLignes();     //récupère une seule fois le nombre total de lignes de la grille
    const int nbColonnes = grille.nbColonnes(); //récupère une seule fois le nombre total de colonnes de la grille

    // Parcourt le carré 3x3 centré sur (ligne, colonne)
    for (int dLigne = -1; dLigne <= 1; ++dLigne) {      // boucle sur le décalage vertical
        for (int dCol = -1; dCol <= 1; ++dCol) {        // boucle sur le décalage horizontal
            if (dLigne == 0 && dCol ==0) {          // vérifie si on est exactement sur la cellule centrale
                continue;
            }

            const int r = ligne + dLigne;       //calcule l'indice de ligne de la cellule voisine candidate
            const int c = colonne + dCol;       //calcule l'indice de colonne de la cellule voisine candidate

            // Vérifie que la voisine reste dans les limites de la grille
            if (r >= 0 && r < nbLignes && c >= 0 && c < nbColonnes) {
                if (grille.cellule(r, c).estVivante()) {    //récupère la cellule à (r, c) et vérifie si elle est vivante
                    ++compteur;
                }
            }
        }
    }

    return compteur;        //renvoie le nombre total de voisines vivantes trouvées
}