#include "palmares.hpp"
#include <iostream>

Palmares::Palmares(const std::string& nomCourse, int annee, int classement)
    : nomCourse(nomCourse), annee(annee), classement(classement) {
}

std::string Palmares::getNomCourse() const {
    return nomCourse;
}

int Palmares::getAnnee() const {
    return annee;
}

int Palmares::getClassement() const {
    return classement;
}

void Palmares::afficher() const {
    std::cout << nomCourse << " (" << annee << ") : "
              << classement << "e place\n";
}