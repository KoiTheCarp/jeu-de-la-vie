#pragma once
#include <memory>

#include "EtatCellule.hpp"

// État d'une cellule vivante.
// « : public EtatCellule » : EtatVivant hérite d'EtatCellule. Partout où le code
// attend un EtatCellule (par exemple le unique_ptr de Cellule), on peut mettre un EtatVivant.
class EtatVivant : public EtatCellule {
public:
        // « override » : cette méthode redéfinit une méthode virtuelle d'EtatCellule.
        // Si la signature ne correspond pas exactement (oubli de const, faute de frappe),
        // le compilateur refuse au lieu de créer silencieusement une nouvelle méthode.

        // Répond vrai : la cellule est vivante.
        bool estVivante() const override;

        // Répond vrai : une cellule vivante normale peut changer d'état (mourir).
        bool estModifiable() const override;

        // Fabrique un nouvel EtatVivant identique. Utilisé quand on copie une Cellule.
        // Le type de retour reste unique_ptr<EtatCellule> (celui de la mère) :
        // la Cellule ne connaît que la mère, pas la fille.
        std::unique_ptr<EtatCellule> cloner() const override;
};
