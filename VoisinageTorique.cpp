#include "VoisinageTorique.hpp"
#include "Grille.hpp"
#include "Cellule.hpp"

// 'const Grille&' : on passe la grille par référence pour éviter une copie, et en const car on ne fait que la lire.
// 'const' en fin de méthode : compter les voisines ne modifie pas l'objet VoisinageTorique.
int VoisinageTorique::compterVoisinesVivantes(const Grille& grille, int ligne, int colonne) const {
        int compteur = 0;       // initialise à 0 la variable qui comptera les voisines vivantes
        const int nbLignes = grille.nbLignes();         // récupère une seule fois le nombre total de lignes de la grille
        const int nbColonnes = grille.nbColonnes();     // récupère une seule fois le nombre total de colonnes de la grille

        // Parcourt le carré 3x3 centré sur (ligne, colonne)
        for (int dLigne = -1; dLigne <= 1; ++dLigne) {          // boucle sur le décalage vertical
                for (int dCol = -1; dCol <= 1; ++dCol) {        // boucle sur le décalage horizontal
                        if (dLigne == 0 && dCol == 0) {         // vérifie si on est exactement sur la cellule centrale
                                continue;                       // la cellule elle-même n'est pas sa propre voisine
                        }

                        // Le modulo fait reboucler l'indice : qui sort d'un bord revient par le bord opposé.
                        // On ajoute nbLignes avant le modulo car en C++ (-1) % n donne -1 (reste négatif) :
                        // avec (-1 + n) % n on obtient bien n - 1, c'est-à-dire la dernière ligne.
                        const int r = (ligne + dLigne + nbLignes) % nbLignes;           // indice de ligne de la voisine
                        const int c = (colonne + dCol + nbColonnes) % nbColonnes;       // indice de colonne de la voisine (même principe)

                        // Pas besoin de vérifier les bornes : grâce au modulo, r et c sont toujours dans la grille
                        if (grille.cellule(r, c).estVivante()) {        // récupère la cellule à (r, c) et vérifie si elle est vivante
                                ++compteur;
                        }
                }
        }

        return compteur;        // renvoie le nombre total de voisines vivantes trouvées
}
