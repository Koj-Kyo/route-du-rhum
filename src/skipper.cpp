#include "skipper.hpp"
#include <iostream>

Skipper::Skipper(const std::string& nom, const std::string& prenom,
                 const std::string& adresse, const std::string& telephone,
                 int age, const std::string& presentation,
                 const std::string& antecedentsMedicaux)
    : Personne(nom, prenom, adresse, telephone),
      age(age), presentation(presentation),
      antecedentsMedicaux(antecedentsMedicaux) {
}

int Skipper::getAge() const {
    return age;
}

std::string Skipper::getPresentation() const {
    return presentation;
}

std::string Skipper::getAntecedentsMedicaux() const {
    return antecedentsMedicaux;
}

const std::vector<Palmares>& Skipper::getPalmares() const {
    return palmares;
}

void Skipper::ajouterPalmares(const Palmares& resultat) {
    palmares.push_back(resultat);
}

void Skipper::afficherCV() const {
    std::cout << prenom << " " << nom << ", " << age << " ans\n"
              << presentation << '\n';

    if (palmares.empty()) {
        std::cout << "Aucun resultat enregistre.\n";
    } else {
        for (const Palmares& resultat : palmares) {
            resultat.afficher();
        }
    }
}

void Skipper::afficher() const {
    afficherInfos();
    std::cout << "Age : " << age << " ans\n"
              << "Presentation : " << presentation << '\n';
}