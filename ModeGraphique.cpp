#include "ModeGraphique.hpp"
#include "JeuDeLaVie.hpp"
#include "Grille.hpp"
#include "Cellule.hpp"
#include "Motif.hpp"

#include <SFML/Graphics.hpp>
#include <algorithm>     // std::min, std::clamp
#include <cstdio>        // std::snprintf
#include <optional>      // Pour std::optional (renvoyé par pollEvent en SFML 3)
#include <string>

// Namespace anonyme : ces constantes ne sont visibles que dans ce fichier .cpp
namespace {
        const unsigned int LARGEUR_FENETRE = 1000;   // Taille de la fenêtre au lancement, en pixels
        const unsigned int HAUTEUR_FENETRE = 750;
        const float HAUTEUR_BARRE = 70.f;            // Barre d'infos en bas
        const float MARGE = 16.f;                    // Marge autour de la grille

        // Police déjà installée sur Ubuntu : rien à ajouter au projet
        const char* CHEMIN_POLICE = "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf";

        // Couleurs utilisées pour dessiner les cellules
        const sf::Color COULEUR_FOND(18, 20, 26);                  // Fond de la fenêtre
        const sf::Color COULEUR_MORTE(34, 38, 48);                 // Gris très foncé
        const sf::Color COULEUR_VIVANTE(46, 204, 113);             // Vert
        const sf::Color COULEUR_OBSTACLE_MORT(95, 100, 112);       // Gris
        const sf::Color COULEUR_OBSTACLE_VIVANT(185, 190, 200);    // Gris clair
        const sf::Color COULEUR_BARRE(26, 29, 37);
        const sf::Color COULEUR_TEXTE(225, 228, 235);
        const sf::Color COULEUR_TEXTE_DISCRET(135, 142, 158);
        const sf::Color COULEUR_PAUSE(241, 196, 15);               // Jaune
        const sf::Color COULEUR_TERMINE(231, 76, 60);              // Rouge

        // Texte SFML depuis une chaîne UTF-8 (sinon les accents s'affichent mal)
        sf::Text creerTexte(const sf::Font& police, const std::string& contenu, unsigned int taille, sf::Color couleur) {
                sf::Text texte(police, sf::String::fromUtf8(contenu.begin(), contenu.end()), taille);
                texte.setFillColor(couleur);
                return texte;
        }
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

        // openFromFile renvoie false si le fichier manque : on garde l'info au lieu de planter
        policeChargee_ = police_.openFromFile(CHEMIN_POLICE);
}

// Boucle principale : événements -> avancer si le délai est écoulé -> affichage
void ModeGraphique::lancer(JeuDeLaVie& jeu)
{
        // Fenêtre de taille fixe au départ, quelle que soit la taille de la grille :
        // ce sont les cases qui s'adaptent à la fenêtre, pas l'inverse.
        sf::RenderWindow fenetre(sf::VideoMode({LARGEUR_FENETRE, HAUTEUR_FENETRE}), "Jeu de la vie");
        fenetre.setFramerateLimit(60);   // Limite à 60 images/s pour ne pas utiliser 100 % du processeur

        placerGrille(fenetre, jeu.grille());

        // Horloge plutôt que sleep : la fenêtre reste réactive (fermeture, touches)
        // pendant qu'on attend le prochain pas de simulation.
        sf::Clock horloge;

        while (fenetre.isOpen()) {
                gererEvenements(fenetre, jeu);

                // On avance seulement si le délai est écoulé, hors pause, et si le jeu n'est pas fini.
                // Si le jeu est terminé, on continue d'afficher la dernière grille.
                if (!enPause_ && horloge.getElapsedTime().asSeconds() >= delaiSecondes_ && !jeu.estTerminer()) {
                        avancer(jeu);
                        horloge.restart();
                }

                afficher(fenetre, jeu);
        }
}

void ModeGraphique::avancer(JeuDeLaVie& jeu)
{
        jeu.avancer();
        ++iteration_;
}

// Calcule la plus grande case carrée qui fait tenir toute la grille au-dessus de la barre, et centre la grille
void ModeGraphique::placerGrille(const sf::RenderWindow& fenetre, const Grille& grille)
{
        const float largeurDispo = fenetre.getSize().x - 2 * MARGE;
        const float hauteurDispo = fenetre.getSize().y - HAUTEUR_BARRE - 2 * MARGE;

        tailleCase_ = std::min(largeurDispo / grille.nbColonnes(), hauteurDispo / grille.nbLignes());

        origine_ = {MARGE + (largeurDispo - tailleCase_ * grille.nbColonnes()) / 2.f,
                    MARGE + (hauteurDispo - tailleCase_ * grille.nbLignes()) / 2.f};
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

                // La fenêtre change de taille : la vue reprend la nouvelle taille (sinon l'image est étirée)
                // et on recalcule la taille des cases.
                else if (const auto* redimension = evenement->getIf<sf::Event::Resized>()) {
                        const sf::Vector2f taille(redimension->size);
                        fenetre.setView(sf::View(sf::FloatRect({0.f, 0.f}, taille)));
                        placerGrille(fenetre, jeu.grille());
                }

                // getIf renvoie un pointeur vers l'événement clavier, ou nullptr si ce n'en est pas un
                else if (const auto* touche = evenement->getIf<sf::Event::KeyPressed>()) {

                        if (touche->code == sf::Keyboard::Key::Escape) {
                                fenetre.close();
                        }
                        else if (touche->code == sf::Keyboard::Key::Space) {
                                enPause_ = !enPause_;
                        }
                        else if (touche->code == sf::Keyboard::Key::N) {
                                // Pas à pas : une seule itération (pratique en pause)
                                if (!jeu.estTerminer()) {
                                        avancer(jeu);
                                }
                        }
                        else if (touche->code == sf::Keyboard::Key::Up) {
                                // Plus vite : délai divisé par 1,5 (bornes : 0,01 s à 2 s)
                                delaiSecondes_ = std::clamp(delaiSecondes_ / 1.5f, 0.01f, 2.f);
                        }
                        else if (touche->code == sf::Keyboard::Key::Down) {
                                delaiSecondes_ = std::clamp(delaiSecondes_ * 1.5f, 0.01f, 2.f);
                        }
                        else {
                                // Pointeur const : on lit le motif stocké dans la bibliothèque sans le copier.
                                // nullptr signifie qu'aucun motif n'est associé à cette touche.
                                const Motif* motif = motifs_.motif(touche->code);

                                if (motif != nullptr) {
                                        // Position de la souris dans la fenêtre, convertie dans les coordonnées de la vue
                                        const sf::Vector2f souris = fenetre.mapPixelToCoords(sf::Mouse::getPosition(fenetre));

                                        // Conversion pixels -> case : on retire le coin de la grille, puis on divise par la taille d'une case
                                        const int ligne = static_cast<int>((souris.y - origine_.y) / tailleCase_);
                                        const int colonne = static_cast<int>((souris.x - origine_.x) / tailleCase_);

                                        // On applique le motif seulement si la souris est dans la grille
                                        const Grille& grille = jeu.grille();
                                        if (souris.x >= origine_.x && souris.y >= origine_.y
                                            && ligne < grille.nbLignes() && colonne < grille.nbColonnes()) {
                                                jeu.appliquerMotif(*motif, ligne, colonne);   // *motif : on passe l'objet pointé
                                        }
                                }
                        }
                }
        }
}

// Dessine la grille puis la barre : 'const JeuDeLaVie&' car on lit le jeu sans le modifier
void ModeGraphique::afficher(sf::RenderWindow& fenetre, const JeuDeLaVie& jeu)
{
        const Grille& grille = jeu.grille();
        fenetre.clear(COULEUR_FOND);

        // Un seul rectangle réutilisé pour toutes les cases (on change juste position et couleur).
        // 90 % de la case : il reste un petit espace qui dessine le quadrillage.
        const float cote = tailleCase_ * 0.9f;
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
                                rectangle.setFillColor(COULEUR_MORTE);
                        }

                        // x correspond à la colonne, y à la ligne. SFML attend des float.
                        rectangle.setPosition({origine_.x + colonne * tailleCase_,
                                               origine_.y + ligne * tailleCase_});
                        fenetre.draw(rectangle);
                }
        }

        dessinerBarre(fenetre, jeu);
        fenetre.display();   // Affiche à l'écran ce qui vient d'être dessiné
}

void ModeGraphique::dessinerBarre(sf::RenderWindow& fenetre, const JeuDeLaVie& jeu)
{
        const float largeur = static_cast<float>(fenetre.getSize().x);
        const float haut = fenetre.getSize().y - HAUTEUR_BARRE;

        sf::RectangleShape barre({largeur, HAUTEUR_BARRE});
        barre.setPosition({0.f, haut});
        barre.setFillColor(COULEUR_BARRE);
        fenetre.draw(barre);

        if (!policeChargee_) {
                return;   // pas de police : la barre reste vide, mais le programme marche
        }

        // Nombre de cellules vivantes, compté sur la grille affichée
        const Grille& grille = jeu.grille();
        int vivantes = 0;
        for (int ligne = 0; ligne < grille.nbLignes(); ++ligne) {
                for (int colonne = 0; colonne < grille.nbColonnes(); ++colonne) {
                        if (grille.cellule(ligne, colonne).estVivante()) {
                                ++vivantes;
                        }
                }
        }

        // État de la simulation, avec sa couleur
        std::string etat = "En cours";
        sf::Color couleurEtat = COULEUR_VIVANTE;
        if (jeu.estTerminer()) {
                etat = "Terminé";
                couleurEtat = COULEUR_TERMINE;
        }
        else if (enPause_) {
                etat = "En pause";
                couleurEtat = COULEUR_PAUSE;
        }

        sf::Text texteEtat = creerTexte(police_, etat, 18, couleurEtat);
        texteEtat.setPosition({MARGE, haut + 10.f});
        fenetre.draw(texteEtat);

        char infos[128];
        std::snprintf(infos, sizeof(infos), "Itération %d     Vivantes %d     Délai %.2f s",
                      iteration_, vivantes, delaiSecondes_);
        sf::Text texteInfos = creerTexte(police_, infos, 16, COULEUR_TEXTE);
        texteInfos.setPosition({MARGE + 110.f, haut + 12.f});
        fenetre.draw(texteInfos);

        // Légende : un carré de couleur suivi de son nom
        struct ElementLegende { sf::Color couleur; const char* nom; };
        const ElementLegende legende[] = {
                {COULEUR_VIVANTE, "Vivante"},
                {COULEUR_MORTE, "Morte"},
                {COULEUR_OBSTACLE_VIVANT, "Obstacle vivant"},
                {COULEUR_OBSTACLE_MORT, "Obstacle mort"},
        };
        float x = MARGE;
        const float y = haut + 44.f;
        for (const ElementLegende& element : legende) {
                sf::RectangleShape carre({12.f, 12.f});
                carre.setPosition({x, y + 2.f});
                carre.setFillColor(element.couleur);
                carre.setOutlineThickness(1.f);
                carre.setOutlineColor(COULEUR_TEXTE_DISCRET);
                fenetre.draw(carre);

                sf::Text nom = creerTexte(police_, element.nom, 13, COULEUR_TEXTE_DISCRET);
                nom.setPosition({x + 18.f, y});
                fenetre.draw(nom);
                x += 18.f + nom.getLocalBounds().size.x + 22.f;
        }

        // Raccourcis clavier, à droite de la légende
        sf::Text aide = creerTexte(police_, "Espace pause   N pas à pas   Haut/Bas vitesse   G C B motifs",
                                   13, COULEUR_TEXTE_DISCRET);
        aide.setPosition({largeur - aide.getLocalBounds().size.x - MARGE, y});
        fenetre.draw(aide);
}
