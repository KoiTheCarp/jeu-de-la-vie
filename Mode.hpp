#pragma once

class JeuDeLaVie;

class Mode {
    public:
        virtual void lancer(JeuDeLaVie& jeu) = 0;
        virtual ~Mode() {}
};