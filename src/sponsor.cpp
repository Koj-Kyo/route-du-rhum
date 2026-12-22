#include "sponsor.hpp"
#include <iostream>

Sponsor::Sponsor(const std::string& nom, const std::string& telephone,
                 const std::string& adresse, const std::string& nomContact)
    : nom(nom), telephone(telephone), adresse(adresse), nomContact(nomContact) {
}

std::string Sponsor::getNom() const {
    return nom;
}

std::string Sponsor::getTelephone() const {
    return telephone;
}

std::string Sponsor::getAdresse() const {
    return adresse;
}

std::string Sponsor::getNomContact() const {
    return nomContact;
}

void Sponsor::afficher() const {
    std::cout << "Sponsor : " << nom << '\n'
              << "Telephone : " << telephone << '\n'
              << "Adresse : " << adresse << '\n'
              << "Contact : " << nomContact << '\n';
}