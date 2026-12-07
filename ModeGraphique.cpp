#include "ModeGraphique.hpp"
#include "JeuDeLaVie.hpp"
#include "Grille.hpp"
#include "Cellule.hpp"
#include "Motif.hpp"

#include <SFML/Graphics.hpp>
#include <optional>      // Pour std::optional (renvoyé par pollEvent en SFML 3)
#include <vector>

// Namespace anonyme : ces constantes ne sont visibles que dans ce fichier .cpp
namespace {
        const int TAILLE_CASE = 10;   // Taille d'une case à l'écran, en pixels

        // Couleurs utilisées pour dessiner les cellules
        const sf::Color COULEUR_VIVANTE(255, 255, 255);          // Blanc
        const sf::Color COULEUR_MORTE(20, 20, 20);               // Gris très foncé (= fond)
        const sf::Color COULEUR_OBSTACLE_MORT(128, 128, 128);    // Gris
        const sf::Color COULEUR_OBSTACLE_VIVANT(255, 0, 0);      // Rouge
}

// Constructeur : la liste d'initialisation remplit l'attribut avant d'entrer dans le corps.
// On enregistre ensuite les motifs disponibles au clavier.
ModeGraphique::ModeGraphique(float delaiSecondes)
        : delaiSecondes_(delaiSecondes)
{
        // Planeur (glider) : se déplace en diagonale. 1 = vivante, 0 = morte.
        motifs_.ajouterMotif(sf::Keyboard::Key::G, Motif("Planeur", {{0, 1, 0},
                                                                      {0, 0, 1},
                                                                      {1, 1, 1}}));

        // Clignotant : 3 cellules en ligne, oscille entre horizontal et vertical
        motifs_.ajouterMotif(sf::Keyboard::Key::C, Motif("Clignotant", {{1, 1, 1}}));

        // Bloc 2x2 : motif stable, ne bouge jamais
        motifs_.ajouterMotif(sf::Keyboard::Key::B, Motif("Bloc", {{1, 1},
                                                                  {1, 1}}));
}

// Boucle principale : événements -> avancer si le délai est écoulé -> affichage
void ModeGraphique::lancer(JeuDeLaVie& jeu)
{
        // Taille de la fenêtre calculée à partir de la grille.
        // static_cast car VideoMode attend des unsigned int et la grille donne des int.
        const unsigned int largeur = static_cast<unsigned int>(jeu.grille().nbColonnes() * TAILLE_CASE);
        const unsigned int hauteur = static_cast<unsigned int>(jeu.grille().nbLignes() * TAILLE_CASE);

        sf::RenderWindow fenetre(sf::VideoMode({largeur, hauteur}), "Jeu de la vie");
        fenetre.setFramerateLimit(60);   // Limite à 60 images/s pour ne pas utiliser 100 % du processeur

        // Horloge plutôt que sleep : la fenêtre reste réactive (fermeture, touches)
        // pendant qu'on attend le prochain pas de simulation.
        sf::Clock horloge;

        while (fenetre.isOpen()) {
                gererEvenements(fenetre, jeu);

                // On avance seulement si le délai est écoulé ET que le jeu n'est pas fini.
                // Si le jeu est terminé, on continue d'afficher la dernière grille.
                if (horloge.getElapsedTime().asSeconds() >= delaiSecondes_ && !jeu.estTerminer()) {
                        jeu.avancer();
                        horloge.restart();
                }

                afficher(fenetre, jeu.grille());
        }
}

// Traite tous les événements en attente depuis le dernier tour de boucle
void ModeGraphique::gererEvenements(sf::RenderWindow& fenetre, JeuDeLaVie& jeu)
{
        // En SFML 3, pollEvent renvoie un std::optional : vide quand il n'y a plus d'événement,
        // ce qui arrête la boucle.
        while (const std::optional evenement = fenetre.pollEvent()) {

                // Clic sur la croix de la fenêtre
                if (evenement->is<sf::Event::Closed>()) {
                        fenetre.close();
                }

                // getIf renvoie un pointeur vers l'événement clavier, ou nullptr si ce n'en est pas un
                else if (const auto* touche = evenement->getIf<sf::Event::KeyPressed>()) {

                        if (touche->code == sf::Keyboard::Key::Escape) {
                                fenetre.close();
                        }
                        else {
                                // Pointeur const : on lit le motif stocké dans la bibliothèque sans le copier.
                                // nullptr signifie qu'aucun motif n'est associé à cette touche.
                                const Motif* motif = motifs_.motif(touche->code);

                                if (motif != nullptr) {
                                        // Position de la souris relative à la fenêtre (en pixels)
                                        const sf::Vector2i souris = sf::Mouse::getPosition(fenetre);

                                        // Si la fenêtre a été agrandie, l'image est étirée : mapPixelToCoords
                                        // remet la position de la souris dans les coordonnées de la grille dessinée.
                                        const sf::Vector2f position = fenetre.mapPixelToCoords(souris);

                                        // Conversion -> case : division par la taille d'une case
                                        const int ligne = static_cast<int>(position.y) / TAILLE_CASE;
                                        const int colonne = static_cast<int>(position.x) / TAILLE_CASE;

                                        // On applique le motif seulement si la souris est dans la grille
                                        const Grille& grille = jeu.grille();
                                        if (ligne >= 0 && ligne < grille.nbLignes()
                                            && colonne >= 0 && colonne < grille.nbColonnes()) {
                                                jeu.appliquerMotif(*motif, ligne, colonne);   // *motif : on passe l'objet pointé
                                        }
                                }
                        }
                }
        }
}

// Dessine la grille : 'const Grille&' car on lit la grille sans la copier ni la modifier
void ModeGraphique::afficher(sf::RenderWindow& fenetre, const Grille& grille)
{
        // On efface avec la couleur des cellules mortes : inutile de dessiner les mortes ensuite
        fenetre.clear(COULEUR_MORTE);

        // Un seul rectangle réutilisé pour toutes les cases (on change juste position et couleur).
        // Taille - 1 pixel pour laisser une fine séparation entre les cases.
        const float cote = static_cast<float>(TAILLE_CASE - 1);
        sf::RectangleShape rectangle({cote, cote});

        for (int ligne = 0; ligne < grille.nbLignes(); ++ligne) {
                for (int colonne = 0; colonne < grille.nbColonnes(); ++colonne) {

                        // Référence const : on lit la cellule sans la copier
                        const Cellule& cellule = grille.cellule(ligne, colonne);
                        const bool estObstacle = !cellule.estModifiable();

                        // Choix de la couleur selon le type de cellule
                        if (estObstacle && cellule.estVivante()) {
                                rectangle.setFillColor(COULEUR_OBSTACLE_VIVANT);
                        }
                        else if (estObstacle) {
                                rectangle.setFillColor(COULEUR_OBSTACLE_MORT);
                        }
                        else if (cellule.estVivante()) {
                                rectangle.setFillColor(COULEUR_VIVANTE);
                        }
                        else {
                                continue;   // Cellule morte normale : déjà de la couleur du fond
                        }

                        // x correspond à la colonne, y à la ligne. SFML attend des float.
                        rectangle.setPosition({static_cast<float>(colonne * TAILLE_CASE),
                                               static_cast<float>(ligne * TAILLE_CASE)});
                        fenetre.draw(rectangle);
                }
        }

        fenetre.display();   // Affiche à l'écran ce qui vient d'être dessiné
}
