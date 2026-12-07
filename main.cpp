// Point d'entrée du programme.
//
// Utilisation :
//   ./main <fichier>                      mode console, 100 itérations au plus
//   ./main <fichier> console [n]          mode console, n itérations au plus (ou « c »)
//   ./main <fichier> graphique [délai]    mode graphique, délai en secondes entre deux itérations (ou « g »)
//   ./main --tests [dossier]              lance les tests unitaires (dossier « tests » par défaut)
//
// Options (bonus), à ajouter n'importe où après le fichier :
//   --torique   ou -t    grille torique : les bords opposés se touchent
//   --parallele ou -p    calcul de chaque itération réparti sur plusieurs threads
//
// main ne contient aucune règle du jeu : il lit les arguments, assemble les objets
// (grille, règle, voisinage, mise à jour, mode) puis lance le mode choisi.

#include <exception>    // std::exception
#include <filesystem>   // std::filesystem::path
#include <iostream>     // std::cout, std::cerr
#include <limits>       // std::numeric_limits
#include <memory>       // std::unique_ptr, std::make_unique
#include <string>       // std::string, std::stoi, std::stof
#include <utility>      // std::move
#include <vector>       // std::vector

#include "FichierGrille.hpp"
#include "JeuDeLaVie.hpp"
#include "MiseAJourParallele.hpp"
#include "MiseAJourSequentielle.hpp"
#include "Mode.hpp"
#include "ModeConsole.hpp"
#include "ModeGraphique.hpp"
#include "RegleConway.hpp"
#include "TestsUnitaires.hpp"
#include "VoisinageBorne.hpp"
#include "VoisinageTorique.hpp"

// Affiche le mode d'emploi (en cas d'arguments manquants ou faux).
void afficherUtilisation() {
        std::cerr << "Utilisation :\n"
                  << "  ./main <fichier> [console|c [n] | graphique|g [delai]] [--torique|-t] [--parallele|-p]\n"
                  << "  ./main --tests [dossier]\n";
}

// Nom du dossier de sortie : « glider.txt » donne « glider_out », placé à côté du fichier d'entrée.
// stem() = nom du fichier sans son extension ; parent_path() = le dossier qui le contient.
std::string dossierSortie(const std::string& cheminEntree) {
        std::filesystem::path chemin(cheminEntree);
        return (chemin.parent_path() / (chemin.stem().string() + "_out")).string();
}

// argc = nombre d'arguments (le nom du programme compte pour 1),
// argv = les arguments sous forme de texte : argv[0] = "./main", argv[1] = le fichier, etc.
int main(int argc, char* argv[]) {
        // On sépare les options (« --torique », « --parallele ») des autres arguments,
        // pour qu'elles puissent être placées n'importe où.
        bool torique = false;
        bool parallele = false;
        std::vector<std::string> arguments;   // les arguments restants, dans l'ordre
        for (int i = 1; i < argc; ++i) {
                std::string argument = argv[i];
                if (argument == "--torique" || argument == "-t") {
                        torique = true;
                } else if (argument == "--parallele" || argument == "-p") {
                        parallele = true;
                } else {
                        arguments.push_back(argument);
                }
        }

        if (arguments.empty()) {
                afficherUtilisation();
                return 1;
        }

        // try / catch : toute exception lancée plus loin (fichier introuvable, argument
        // qui n'est pas un nombre...) arrive ici. On affiche le message et on quitte
        // proprement, au lieu de laisser le programme planter.
        try {
                const std::string& premier = arguments[0];

                // --- Tests unitaires ---
                if (premier == "--tests") {
                        std::string dossierTests = (arguments.size() >= 2) ? arguments[1] : "tests";
                        TestsUnitaires tests;
                        // Code de retour 0 = succès, 1 = au moins un test a échoué.
                        return tests.lancerTousLesTests(dossierTests) ? 0 : 1;
                }

                // --- Choix du mode ---
                std::string nomMode = (arguments.size() >= 2) ? arguments[1] : "console";

                // unique_ptr<Mode> : le pointeur est du type de la mère ; l'objet réel est
                // un ModeConsole ou un ModeGraphique. Plus bas, mode->lancer(jeu) appelle
                // le bon lancer() grâce à « virtual » (polymorphisme).
                std::unique_ptr<Mode> mode;
                int iterationsMax = 0;

                if (nomMode == "console" || nomMode == "c") {
                        // stoi convertit le texte en entier (exception si ce n'est pas un nombre).
                        iterationsMax = (arguments.size() >= 3) ? std::stoi(arguments[2]) : 100;
                        if (iterationsMax <= 0) {
                                std::cerr << "Le nombre d'itérations doit être positif.\n";
                                return 1;
                        }
                        mode = std::make_unique<ModeConsole>(dossierSortie(premier));
                } else if (nomMode == "graphique" || nomMode == "g") {
                        // En mode graphique, pas de limite utile : on tourne jusqu'à fermer
                        // la fenêtre ou jusqu'à ce que la grille ne bouge plus.
                        iterationsMax = std::numeric_limits<int>::max();
                        float delai = (arguments.size() >= 3) ? std::stof(arguments[2]) : 0.2f;
                        mode = std::make_unique<ModeGraphique>(delai);
                } else {
                        afficherUtilisation();
                        return 1;
                }

                // --- Choix des stratégies (bonus) ---
                // Même principe que pour le mode : un pointeur vers la classe mère,
                // et l'objet réel choisi selon les options. JeuDeLaVie ne sait pas lequel il reçoit.
                std::unique_ptr<Voisinage> voisinage;
                if (torique) {
                        voisinage = std::make_unique<VoisinageTorique>();
                } else {
                        voisinage = std::make_unique<VoisinageBorne>();
                }

                std::unique_ptr<MiseAJourGrille> miseAJour;
                if (parallele) {
                        // Nombre de threads par défaut, celui de l'en-tête MiseAJourParallele.hpp.
                        miseAJour = std::make_unique<MiseAJourParallele>();
                } else {
                        miseAJour = std::make_unique<MiseAJourSequentielle>();
                }

                // --- Assemblage du jeu ---
                // La grille est lue dans le fichier, puis transférée au jeu avec les stratégies.
                FichierGrille fichier;
                JeuDeLaVie jeu(fichier.charger(premier),
                               std::make_unique<RegleConway>(),
                               std::move(voisinage),
                               std::move(miseAJour),
                               iterationsMax);

                mode->lancer(jeu);
        } catch (const std::exception& erreur) {
                // what() renvoie le message donné à l'exception (ex. « Impossible d'ouvrir... »).
                std::cerr << "Erreur : " << erreur.what() << '\n';
                return 1;
        }

        return 0;
}
