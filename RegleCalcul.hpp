#pragma once
#include <memory>

#include "EtatCellule.hpp"

class RegleCalcul {
    public:
        virtual std::unique_ptr<EtatCellule> calculerEtatSuivant(bool estVivante, int voisinesVivantes) const = 0;
        virtual ~RegleCalcul() {}
};
