#pragma once      // Évite la double inclusion de ce fichier lors de la compilation

// Pour std::unique_ptr
#include <memory>

#include"Grille.hpp"         // Attributs actuelles et suivante de type Grille
#include "RegleCalcul.hpp"   // Stratégie de calcul de l'état suivant d'une cellule
#include "Voisinage.hpp"     // Stratégie de comptage des cellules voisines
#include "MiseAJourGrille.hpp"  // Stratégie de mise à jour globale de la grille
#include "Motif.hpp"         // Pour appliquer un motif sur la grille courante

// Classe principale
// détient deux grilles (actuelle et suivante) et les stratégies injectées via unique_ptr.
class JeuDeLaVie {
    public :
        // Constructeur paramétré : reçoit une grille initiale et prend la propriété
        // exclusive des trois stratégies (regle, voisinage, miseAJour) ainsi que le max d'itérations.
        JeuDeLaVie(Grille initiale, 
                    std::unique_ptr<RegleCalcul> regle,
                    std::unique_ptr<Voisinage> voisinage,
                    std::unique_ptr<MiseAJourGrille> miseAJour,
                    int iterationsMax);
        
        // --- Fonctions membres spéciales ---
        // Contient des std::unique_ptr (non copiables par défaut) : on interdit la copie
        // pour éviter toute ambiguïté sur la propriété des stratégies, tout en gardant le déplacement.
        JeuDeLaVie(const JeuDeLaVie&) = delete;
        JeuDeLaVie& operator=(const JeuDeLaVie&) = delete;
        JeuDeLaVie(JeuDeLaVie&&) noexcept = default; 
        JeuDeLaVie& operator=(JeuDeLaVie&&) noexcept = default;
        ~JeuDeLaVie() = default;

        // Calcule 'suivante_' à partir de 'actuelle_', échange les deux grilles et incrémente
        bool avancer(); 

        // Indique si la partie est finie (ex. : iterationsMax atteint ou grille stable).
        bool estTerminer() const; 

        // Accès en lecture seule à la grille courante ('actuelle_').
        const Grille& grille () const;

        // Applique un motif sur la grille courante à la position (ligne, colonne).
        void appliquerMotif(const Motif& motif, int ligne, int colonne);

    private: 
        Grille actuelle_;       // Grille affichée / utilisée à l'étape courante
        Grille suivante_;       // Grille tampon calculée à l'étape suivante
        std::unique_ptr<RegleCalcul> regle_;          // Stratégie de règle (ex. : RegleConway)
        std::unique_ptr<Voisinage> voisinage_;        // Stratégie de voisinage (borné / torique)
        std::unique_ptr<MiseAJourGrille> miseAJour_;  // Stratégie d'exécution (séquentiel / parallèle)
        int iterationsMax_;             // Nombre maximal d'itérations autorisées
        int iterationsCourante_;        // Compteur d'itérations déjà effectuées
                  
};