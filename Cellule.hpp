#pragma once
#include <memory>

#include "EtatCellule.hpp"

class Cellule {
private:
        std::unique_ptr<EtatCellule> etat_;
public:
        bool estVivante() const;
        bool estModifiable() const;
        void changerEtat(std::unique_ptr<EtatCellule> etat) ;
        Cellule(const Cellule& autre);
        Cellule();

};