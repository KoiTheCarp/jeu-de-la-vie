#include "MiseAJourParallele.hpp"
#include "Grille.hpp"
#include "Cellule.hpp"
#include "RegleCalcul.hpp"
#include "Voisinage.hpp"
#include <thread>       // std::thread : un fil d'exécution en parallèle
#include <vector>       // std::vector : pour stocker tous les threads lancés
#include <algorithm>    // std::min
#include <memory>       // std::unique_ptr renvoyé par la règle
#include <utility>      // std::move

// Constructeur : on garantit au moins 1 thread (0 ou négatif n'aurait pas de sens)
MiseAJourParallele::MiseAJourParallele(int nombreThreads)
        : nombreThreads_(nombreThreads > 0 ? nombreThreads : 1) {
}

// Même principe que la version séquentielle, mais les lignes sont réparties entre plusieurs threads.
void MiseAJourParallele::mettreAJour(const Grille& actuelle,     // évite de copier la grille, lecture seule
                                     Grille& suivante,           // la grille tampon qui reçoit les nouveaux états
                                     const RegleCalcul& regle,   // n'importe quelle règle, sans copie
                                     const Voisinage& voisinage) {  // n'importe quel voisinage, sans copie

        const int nbLignes = actuelle.nbLignes();       // Récupère une seule fois le nombre de lignes
        const int nbColonnes = actuelle.nbColonnes();   // Récupère une seule fois le nombre de colonnes

        // Grille vide : rien à calculer
        if (nbLignes <= 0) {
                return;
        }

        // Pas plus de threads que de lignes : un thread sans ligne ne servirait à rien
        const int nbThreads = std::min(nombreThreads_, nbLignes);

        // Liste des threads lancés, pour pouvoir les attendre ensuite
        std::vector<std::thread> threads;

        for (int t = 0; t < nbThreads; ++t) {
                // Bloc de lignes contigu attribué au thread t : [ligneDebut, ligneFin[
                // Les blocs se suivent sans se chevaucher et couvrent toutes les lignes.
                const int ligneDebut = t * nbLignes / nbThreads;
                const int ligneFin = (t + 1) * nbLignes / nbThreads;

                // Lambda = petite fonction anonyme exécutée par le thread.
                // [&] : capture par référence (actuelle, suivante, regle, voisinage, nbColonnes)
                //       pour ne rien copier ; ligneDebut et ligneFin sont capturés par copie (on les nomme dans les crochets)
                //       car ces variables locales changent à chaque tour de la boucle.
                // Pas de conflit entre threads :
                //  - chaque thread n'écrit QUE dans ses propres lignes de 'suivante' ;
                //  - 'actuelle', 'regle' et 'voisinage' sont const : on ne fait que les lire,
                //    et plusieurs lectures en même temps ne posent aucun problème.
                threads.emplace_back([&, ligneDebut, ligneFin]() {
                        for (int i = ligneDebut; i < ligneFin; ++i) {
                                for (int j = 0; j < nbColonnes; ++j) {
                                        const Cellule& cellActuelle = actuelle.cellule(i, j);

                                        // Si la cellule est un obstacle (non modifiable), on conserve son état
                                        if (!cellActuelle.estModifiable()) {
                                                continue;
                                        }

                                        // Compte les voisines vivantes selon la stratégie choisie (borné, torique...)
                                        const int voisinesVivantes = voisinage.compterVoisinesVivantes(actuelle, i, j);

                                        // Calcule le nouvel état selon la règle ; la règle nous donne
                                        // un std::unique_ptr : nous en sommes l'unique propriétaire
                                        std::unique_ptr<EtatCellule> nouvelEtat =
                                                regle.calculerEtatSuivant(cellActuelle.estVivante(), voisinesVivantes);

                                        // std::move transfère la propriété à la grille (un unique_ptr ne se copie pas)
                                        suivante.changerEtatCellule(i, j, std::move(nouvelEtat));
                                }
                        }
                });
        }

        // join() : on attend que chaque thread ait fini AVANT de quitter la méthode.
        // Obligatoire car :
        //  - les lambdas utilisent par référence 'actuelle', 'suivante', 'regle'... qui doivent
        //    rester vivants tant que les threads travaillent ;
        //  - détruire un std::thread encore "joignable" (sans join) appelle std::terminate
        //    et arrête brutalement le programme ;
        //  - l'appelant doit trouver 'suivante' complètement calculée au retour.
        for (std::thread& th : threads) {
                th.join();
        }
}
