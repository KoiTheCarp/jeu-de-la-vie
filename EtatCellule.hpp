#pragma once
#include <memory>


class EtatCellule {
    public:
        virtual bool estVivante() const = 0;
        virtual bool estModifiable() const = 0;
        virtual std::unique_ptr<EtatCellule> cloner() const = 0;
        virtual ~EtatCellule() {}
};  
