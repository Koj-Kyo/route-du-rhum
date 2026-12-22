#ifndef CATEGORIE_HPP
#define CATEGORIE_HPP

#include <string>

class Categorie {
private:
    std::string nom;
    std::string typeCoque;
    int longueurMinMm;
    int longueurMaxMm;

public:
    Categorie(const std::string& nom, const std::string& typeCoque,
              int longueurMinMm, int longueurMaxMm);

    std::string getNom() const;
    std::string getTypeCoque() const;
    int getLongueurMinMm() const;
    int getLongueurMaxMm() const;

    bool accepteLongueur(int longueurMm) const;
    void afficher() const;
};

#endif