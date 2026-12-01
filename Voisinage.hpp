#pragma once 

class Grille;     // Déclaration anticipée

class Voisinage {
    public:

        virtual ~Voisinage() = default;    // Destructeur virtuel obligatoire : permet de détruire proprement une sous-classe

        // Méthode virtuelle pure (= 0) : doit être définie dans chaque classe dérivée.
        // 'const' à la fin : compter les voisines ne modifie ni l'objet Voisinage ni la grille.
        virtual int compterVoisinesVivantes(const Grille& grille, int ligne, int colonne) const = 0;


};