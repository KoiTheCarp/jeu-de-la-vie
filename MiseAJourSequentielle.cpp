#include "MiseAJourSequentielle.hpp"
#include "Grille.hpp"
#include "Cellule.hpp"
#include "RegleCalcul.hpp"
#include "Voisinage.hpp"
#include <utility>

//La méthode modifie 'suivante' directement sans renvoyer de valeur.
void MiseAJourSequentielle::mettreAJour(const Grille& actuelle,     //évite de copier la grille
                                        Grille& suivante,           //la grille tampon va recevoir les nouveaux états calculés
                                        const RegleCalcul& regle,   //permet d'utiliser n'importe quelle règle sans la copier
                                        const Voisinage& voisinage) {  //permet d'utiliser n'importe quel voisinage sans le copier
    
    const int nbLignes = actuelle.nbLignes();       // Récupère une seule fois le nombre de lignes
    const int nbColonnes = actuelle.nbColonnes();   // Récupère une seule fois le nombre de colonnes

    // Parcourt chaque case (i, j) de la grille actuelle
    for (int i = 0; i < nbLignes; ++i) {
        for (int j = 0; j < nbColonnes; ++j) {
            const Cellule& cellActuelle = actuelle.cellule(i, j);
            const bool estVivante = cellActuelle.estVivante();

            // Si la cellule est un obstacle (non modifiable), on conserve son état
            if(!cellActuelle.estModifiable()) {
                continue;
            }

            // Compte les voisines vivantes selon la stratégie choisie (borné, torique...)
            const int voisinesVivantes = voisinage.compterVoisinesVivantes(actuelle, i, j);

            // Calcule le nouvel état selon la règle
            auto nouvelEtat = regle.calculerEtatSuivant (estVivante, voisinesVivantes); 

            // Écrit le résultat dans 'suivante' (sans modifier 'actuelle' pendant le tour)
            suivante.changerEtatCellule(i, j, std::move(nouvelEtat));
        }
    }
}