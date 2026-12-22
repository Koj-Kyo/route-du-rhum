#include "categorie.hpp"
#include <iostream>

Categorie::Categorie(const std::string& nom, const std::string& typeCoque,
                     int longueurMinMm, int longueurMaxMm)
    : nom(nom), typeCoque(typeCoque),
      longueurMinMm(longueurMinMm), longueurMaxMm(longueurMaxMm) {
}

std::string Categorie::getNom() const {
    return nom;
}

std::string Categorie::getTypeCoque() const {
    return typeCoque;
}

int Categorie::getLongueurMinMm() const {
    return longueurMinMm;
}

int Categorie::getLongueurMaxMm() const {
    return longueurMaxMm;
}

bool Categorie::accepteLongueur(int longueurMm) const {
    return longueurMm >= longueurMinMm && longueurMm <= longueurMaxMm;
}

void Categorie::afficher() const {
    std::cout << nom << " (" << typeCoque << ") : "
              << longueurMinMm << " a " << longueurMaxMm << " mm"
              << std::endl;
}