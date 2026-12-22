#include "personne.hpp"
#include <iostream>

Personne::Personne(const std::string& nom, const std::string& prenom,
                   const std::string& adresse, const std::string& telephone)
    : nom(nom), prenom(prenom), adresse(adresse), telephone(telephone) {
}

std::string Personne::getNom() const {
    return nom;
}

std::string Personne::getPrenom() const {
    return prenom;
}

std::string Personne::getAdresse() const {
    return adresse;
}

std::string Personne::getTelephone() const {
    return telephone;
}

void Personne::afficherInfos() const {
    std::cout << prenom << " " << nom << '\n'
              << "Adresse : " << adresse << '\n'
              << "Telephone : " << telephone << '\n';
}