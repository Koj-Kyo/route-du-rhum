#ifndef CATEGORIE_HPP
#define CATEGORIE_HPP

#include <string>
using namespace std ;
class Categorie {
private:
    string nom;
    string typeCoque;
    float longueurMin;
    float longueurMax;

public:
    Categorie(const std::string& nom, const std::string& typeCoque,
              float longueurMin, float longueurMax);

    string getNom() const;
    string getTypeCoque() const;
    float getLongueurMin() const;
    float getLongueurMax() const;

    void afficher() const;
};

#endif