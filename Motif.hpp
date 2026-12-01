#pragma once
#include <string>
#include <vector>

class Motif {
    private:
        std::string nom_;
        int largeur_;
        int hauteur_;
        std::vector<std::vector<int>> matrice_;

    public:
        Motif(const std::string& nom, const std::vector<std::vector<int>>& matrice);
        const std::string& nom() const;
        const std::vector<std::vector<int>>& matrice() const;

};

