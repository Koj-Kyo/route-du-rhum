#include "routeur.hpp"
#include <iostream>

Routeur::Routeur(const std::string& nom, const std::string& prenom,
                 const std::string& adresse, const std::string& telephone,
                 const std::string& principalesCourses)
    : Personne(nom, prenom, adresse, telephone),
      principalesCourses(principalesCourses) {
}

std::string Routeur::getPrincipalesCourses() const {
    return principalesCourses;
}

void Routeur::afficher() const {
    afficherInfos();
    std::cout << "Principales courses : " << principalesCourses << '\n';
}