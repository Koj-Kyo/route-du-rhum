#include "bateau.hpp"
#include <algorithm>
#include <iostream>

Bateau::Bateau(const std::string& nom, int longueurMm, int largeurMm,
               Categorie* categorie, Skipper* skipper)
    : nom(nom), longueurMm(longueurMm), largeurMm(largeurMm),
      etat(EtatBateau::EN_ATTENTE), tempsSecondes(0),
      categorie(categorie), skipper(skipper), inscrit(false) {
}

std::string Bateau::getNom() const {
    return nom;
}

int Bateau::getLongueurMm() const {
    return longueurMm;
}

int Bateau::getLargeurMm() const {
    return largeurMm;
}

EtatBateau Bateau::getEtat() const {
    return etat;
}

std::int64_t Bateau::getTempsSecondes() const {
    return tempsSecondes;
}

Categorie* Bateau::getCategorie() const {
    return categorie;
}

Skipper* Bateau::getSkipper() const {
    return skipper;
}

const std::vector<Routeur*>& Bateau::getRouteurs() const {
    return routeurs;
}

const std::vector<Sponsor*>& Bateau::getSponsors() const {
    return sponsors;
}

bool Bateau::ajouterRouteur(Routeur* routeur) {
    if (inscrit || routeur == nullptr ||
        std::find(routeurs.begin(), routeurs.end(), routeur) != routeurs.end()) {
        return false;
    }

    routeurs.push_back(routeur);
    return true;
}

bool Bateau::ajouterSponsor(Sponsor* sponsor) {
    if (inscrit || sponsor == nullptr ||
        std::find(sponsors.begin(), sponsors.end(), sponsor) != sponsors.end()) {
        return false;
    }

    sponsors.push_back(sponsor);
    return true;
}

bool Bateau::estComplet() const {
    return categorie != nullptr && skipper != nullptr
        && !routeurs.empty() && !sponsors.empty();
}

bool Bateau::enregistrerArrivee(std::int64_t secondes) {
    if (etat != EtatBateau::EN_ATTENTE || secondes <= 0) {
        return false;
    }

    etat = EtatBateau::ARRIVE;
    tempsSecondes = secondes;
    return true;
}

bool Bateau::enregistrerAbandon() {
    if (etat != EtatBateau::EN_ATTENTE) {
        return false;
    }

    etat = EtatBateau::ABANDONNE;
    tempsSecondes = 0;
    return true;
}

void Bateau::verrouillerAssociations() {
    // Les associations ne changent plus une fois le bateau inscrit.
    inscrit = true;
}

void Bateau::afficher() const {
    std::cout << "Bateau : " << nom << '\n'
              << "Longueur : " << longueurMm << " mm\n"
              << "Largeur : " << largeurMm << " mm\n";

    if (categorie != nullptr) {
        std::cout << "Categorie : " << categorie->getNom() << '\n';
    }

    if (skipper != nullptr) {
        std::cout << "Skipper : " << skipper->getPrenom()
                  << " " << skipper->getNom() << '\n';
    }

    if (etat == EtatBateau::ARRIVE) {
        std::cout << "Temps : " << tempsSecondes << " secondes\n";
    } else if (etat == EtatBateau::ABANDONNE) {
        std::cout << "Abandon\n";
    } else {
        std::cout << "Resultat en attente\n";
    }
}