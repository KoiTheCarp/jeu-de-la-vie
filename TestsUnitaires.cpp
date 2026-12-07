#include "TestsUnitaires.hpp"

#include <iostream>    // std::cout
#include <memory>      // std::make_unique
#include <utility>     // std::move

#include "FichierGrille.hpp"
#include "JeuDeLaVie.hpp"
#include "MiseAJourParallele.hpp"
#include "MiseAJourSequentielle.hpp"
#include "RegleConway.hpp"
#include "VoisinageBorne.hpp"
#include "VoisinageTorique.hpp"

bool TestsUnitaires::lancerTest(Grille initiale, Grille attendue, int n, bool torique, bool parallele) const {
        // Voisinage et mise à jour choisis selon le test (bonus), comme dans main.
        std::unique_ptr<Voisinage> voisinage;
        if (torique) {
                voisinage = std::make_unique<VoisinageTorique>();
        } else {
                voisinage = std::make_unique<VoisinageBorne>();
        }
        std::unique_ptr<MiseAJourGrille> miseAJour;
        if (parallele) {
                // 3 threads : assez pour que plusieurs threads se partagent les lignes,
                // même sur un PC à un seul cœur.
                miseAJour = std::make_unique<MiseAJourParallele>(3);
        } else {
                miseAJour = std::make_unique<MiseAJourSequentielle>();
        }

        // On monte un jeu complet avec les règles de Conway, limité à n itérations.
        // std::move : la grille et les stratégies sont transférées au jeu (pas de copie).
        JeuDeLaVie jeu(std::move(initiale),
                       std::make_unique<RegleConway>(),
                       std::move(voisinage),
                       std::move(miseAJour),
                       n);

        // Le jeu s'arrête après n itérations, ou plus tôt si la grille ne bouge plus
        // (dans ce cas, la grille aurait de toute façon été la même après n itérations).
        while (!jeu.estTerminer()) {
                jeu.avancer();
        }

        return jeu.grille().estEgale(attendue);
}

bool TestsUnitaires::lancerTousLesTests(const std::string& dossierTests) const {
        // Chaque test : un fichier de départ, un fichier attendu, un nombre d'itérations.
        // Les grilles sont lues avec FichierGrille, donc la lecture des fichiers est testée aussi.
        struct CasDeTest {
                std::string nom;
                std::string fichierInitial;
                std::string fichierAttendu;
                int iterations;
                bool torique;
                bool parallele;
        };

        // - clignotant : oscille avec une période de 2 (horizontal -> vertical -> horizontal) ;
        // - bloc : figure stable, ne change jamais ;
        // - planeur : après 4 itérations, il a avancé d'une case en diagonale ;
        // - obstacles (bonus) : un clignotant bloqué par un obstacle mort (2) là où une cellule
        //   devrait naître, et un obstacle vivant (3) isolé qui devrait mourir mais reste vivant ;
        // - torique (bonus) : sur une grille torique de 8 x 8, le planeur avance d'une case
        //   toutes les 4 itérations ; après 32 itérations il a fait le tour et revient au départ.
        //   Avec des bords (voisinage borné), il s'écraserait dans un coin : le test échouerait ;
        // - parallèle (bonus) : la mise à jour sur plusieurs threads donne les mêmes résultats
        //   que la mise à jour séquentielle (mêmes fichiers attendus).
        const CasDeTest cas[] = {
                {"clignotant, 1 iteration", "clignotant_initial.txt", "clignotant_attendu_1.txt", 1, false, false},
                {"clignotant, 2 iterations", "clignotant_initial.txt", "clignotant_initial.txt", 2, false, false},
                {"bloc, 5 iterations", "bloc.txt", "bloc.txt", 5, false, false},
                {"planeur, 4 iterations", "planeur_initial.txt", "planeur_attendu_4.txt", 4, false, false},
                {"obstacles, 1 iteration", "obstacles_initial.txt", "obstacles_attendu_1.txt", 1, false, false},
                {"torique : planeur, 32 iterations", "torique_planeur.txt", "torique_planeur.txt", 32, true, false},
                {"parallele : planeur, 4 iterations", "planeur_initial.txt", "planeur_attendu_4.txt", 4, false, true},
                {"parallele : obstacles, 1 iteration", "obstacles_initial.txt", "obstacles_attendu_1.txt", 1, false, true},
        };

        FichierGrille fichier;
        bool tousReussis = true;

        for (const CasDeTest& test : cas) {
                bool reussi = lancerTest(fichier.charger(dossierTests + "/" + test.fichierInitial),
                                         fichier.charger(dossierTests + "/" + test.fichierAttendu),
                                         test.iterations, test.torique, test.parallele);
                std::cout << (reussi ? "[OK]    " : "[ECHEC] ") << test.nom << '\n';
                // tousReussis ne redevient jamais vrai après un échec.
                tousReussis = tousReussis && reussi;
        }

        return tousReussis;
}
