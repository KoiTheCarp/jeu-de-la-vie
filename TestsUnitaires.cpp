#include "TestsUnitaires.hpp"

#include <iostream>    // std::cout
#include <memory>      // std::make_unique
#include <utility>     // std::move

#include "FichierGrille.hpp"
#include "JeuDeLaVie.hpp"
#include "MiseAJourSequentielle.hpp"
#include "RegleConway.hpp"
#include "VoisinageBorne.hpp"

bool TestsUnitaires::lancerTest(Grille initiale, Grille attendue, int n) const {
        // On monte un jeu complet avec les règles de Conway, le voisinage borné
        // et la mise à jour séquentielle, limité à n itérations.
        // std::move : la grille et les stratégies sont transférées au jeu (pas de copie).
        JeuDeLaVie jeu(std::move(initiale),
                       std::make_unique<RegleConway>(),
                       std::make_unique<VoisinageBorne>(),
                       std::make_unique<MiseAJourSequentielle>(),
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
        };

        // - clignotant : oscille avec une période de 2 (horizontal -> vertical -> horizontal) ;
        // - bloc : figure stable, ne change jamais ;
        // - planeur : après 4 itérations, il a avancé d'une case en diagonale ;
        // - obstacles (bonus) : un clignotant bloqué par un obstacle mort (2) là où une cellule
        //   devrait naître, et un obstacle vivant (3) isolé qui devrait mourir mais reste vivant.
        const CasDeTest cas[] = {
                {"clignotant, 1 iteration", "clignotant_initial.txt", "clignotant_attendu_1.txt", 1},
                {"clignotant, 2 iterations", "clignotant_initial.txt", "clignotant_initial.txt", 2},
                {"bloc, 5 iterations", "bloc.txt", "bloc.txt", 5},
                {"planeur, 4 iterations", "planeur_initial.txt", "planeur_attendu_4.txt", 4},
                {"obstacles, 1 iteration", "obstacles_initial.txt", "obstacles_attendu_1.txt", 1},
        };

        FichierGrille fichier;
        bool tousReussis = true;

        for (const CasDeTest& test : cas) {
                bool reussi = lancerTest(fichier.charger(dossierTests + "/" + test.fichierInitial),
                                         fichier.charger(dossierTests + "/" + test.fichierAttendu),
                                         test.iterations);
                std::cout << (reussi ? "[OK]    " : "[ECHEC] ") << test.nom << '\n';
                // tousReussis ne redevient jamais vrai après un échec.
                tousReussis = tousReussis && reussi;
        }

        return tousReussis;
}
