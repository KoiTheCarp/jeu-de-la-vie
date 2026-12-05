#pragma once
#include <memory>

// On inclut la définition complète d'EtatCellule (pas seulement « class EtatCellule; ») :
// le unique_ptr doit pouvoir détruire l'état, donc le compilateur doit connaître
// son destructeur virtuel, qui est écrit dans EtatCellule.hpp.
#include "EtatCellule.hpp"

// Une case de la grille.
// La cellule ne sait pas elle-même si elle est vivante ou morte : elle délègue
// cette question à son état (EtatVivant, EtatMort...). Pour faire mourir ou naître
// la cellule, on lui donne un nouvel état : c'est le polymorphisme d'héritage
// demandé par l'énoncé.
class Cellule {
private:
        // L'état actuel de la cellule.
        // - Pointeur, parce qu'EtatCellule est abstraite (impossible de créer un
        //   objet EtatCellule) et que l'état réel peut être n'importe quelle classe fille.
        // - unique_ptr, parce qu'il fait le delete tout seul : la cellule « possède »
        //   son état, et l'ancien état est détruit quand on le remplace (pas de fuite).
        std::unique_ptr<EtatCellule> etat_;

public:
        // Constructeur par défaut : une cellule neuve est morte (EtatMort).
        // Il faut l'écrire nous-mêmes, car dès qu'on écrit un constructeur
        // (ici celui de copie), le compilateur n'écrit plus celui-ci.
        Cellule();

        // Constructeur de copie : utilisé par « Cellule b = a; » (b est créé à partir de a).
        // On ne peut pas copier le unique_ptr (un seul possesseur par état),
        // donc on fabrique un nouvel état identique avec etat_->cloner().
        // - const : on lit a sans pouvoir le modifier par erreur.
        // - & : « autre » est a lui-même (un alias), pas une copie de a.
        Cellule(const Cellule& autre);

        // Opérateur d'affectation : utilisé par « b = a; » quand b existe déjà.
        // « b = a; » revient à appeler « b.operator=(a); ».
        // Même problème que pour la copie : celui écrit par le compilateur
        // essaierait de copier le unique_ptr, et ne compile pas. On clone donc l'état.
        // Il renvoie Cellule& (b lui-même) pour permettre « c = b = a; », comme avec des int.
        Cellule& operator=(const Cellule& autre);

        // Demande à l'état si la cellule est vivante.
        // const : la méthode lit la cellule, elle ne la modifie pas.
        bool estVivante() const;

        // Demande à l'état si la cellule peut changer (faux pour un obstacle, en bonus).
        bool estModifiable() const;

        // Remplace l'état de la cellule par un nouvel état.
        // Le paramètre est un unique_ptr reçu par valeur : l'appelant doit nous
        // le transférer avec std::move, et la cellule en devient le seul possesseur.
        // Pas de const : la méthode modifie etat_.
        void changerEtat(std::unique_ptr<EtatCellule> etat);
};
