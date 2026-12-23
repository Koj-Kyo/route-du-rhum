#include "course.hpp"
#include <algorithm>
#include <utility>
#include <iostream>
#include <stdexcept>

Course::Course(const std::string& nom, int annee)
    : nom(nom), annee(annee) {
}

Categorie* Course::ajouterCategorie(std::unique_ptr<Categorie> categorie) {
    if (categorie == nullptr) {
        return nullptr;
    }

    Categorie* pointeur = categorie.get();
    categories.push_back(std::move(categorie));
    return pointeur;
}

Skipper* Course::ajouterSkipper(std::unique_ptr<Skipper> skipper) {
    if (skipper == nullptr) {
        return nullptr;
    }

    Skipper* pointeur = skipper.get();
    personnes.push_back(std::move(skipper));
    return pointeur;
}

Routeur* Course::ajouterRouteur(std::unique_ptr<Routeur> routeur) {
    if (routeur == nullptr) {
        return nullptr;
    }

    Routeur* pointeur = routeur.get();
    personnes.push_back(std::move(routeur));
    return pointeur;
}

Sponsor* Course::ajouterSponsor(std::unique_ptr<Sponsor> sponsor) {
    if (sponsor == nullptr) {
        return nullptr;
    }

    Sponsor* pointeur = sponsor.get();
    sponsors.push_back(std::move(sponsor));
    return pointeur;
}

Bateau* Course::ajouterBateau(std::unique_ptr<Bateau>& bateau) {
    if (bateau == nullptr || !bateau->estComplet()) {
        return nullptr;
    }

    if (bateau->getLongueurMm() <= 0 || bateau->getLargeurMm() <= 0) {
        return nullptr;
    }

    bool categorieInscrite = false;
    for (const auto& categorie : categories) {
        if (categorie.get() == bateau->getCategorie()) {
            categorieInscrite = true;
        }
    }

    if (!categorieInscrite ||
        !bateau->getCategorie()->accepteLongueur(bateau->getLongueurMm())) {
        return nullptr;
    }

    bool skipperInscrit = false;
    for (const auto& personne : personnes) {
        if (personne.get() == bateau->getSkipper()) {
            skipperInscrit = true;
        }
    }

    if (!skipperInscrit) {
        return nullptr;
    }

    for (const auto& bateauInscrit : bateaux) {
        if (bateauInscrit->getSkipper() == bateau->getSkipper()) {
            return nullptr;
        }
    }

    for (Routeur* routeur : bateau->getRouteurs()) {
        bool routeurInscrit = false;

        for (const auto& personne : personnes) {
            if (personne.get() == routeur) {
                routeurInscrit = true;
            }
        }

        if (!routeurInscrit) {
            return nullptr;
        }

        int nombreBateaux = 0;
        for (const auto& bateauInscrit : bateaux) {
            const auto& routeurs = bateauInscrit->getRouteurs();

            if (std::find(routeurs.begin(), routeurs.end(), routeur)
                != routeurs.end()) {
                nombreBateaux++;
            }
        }

        // Un routeur ne peut suivre que trois bateaux dans la course.
        if (nombreBateaux >= 3) {
            return nullptr;
        }
    }

    for (Sponsor* sponsor : bateau->getSponsors()) {
        bool sponsorInscrit = false;

        for (const auto& sponsorCourse : sponsors) {
            if (sponsorCourse.get() == sponsor) {
                sponsorInscrit = true;
            }
        }

        if (!sponsorInscrit) {
            return nullptr;
        }
    }

    // La course prend possession du bateau seulement si tout est valide.
    Bateau* pointeur = bateau.get();
    bateaux.push_back(std::move(bateau));
    pointeur->verrouillerAssociations();
    return pointeur;
}

std::optional<Classement> Course::calculerClassementAbsolu() const {
    Classement classement;

    for (const auto& bateau : bateaux) {
        // On attend tous les resultats avant de publier le classement.
        if (bateau->getEtat() == EtatBateau::EN_ATTENTE) {
            return std::nullopt;
        }

        if (bateau->getEtat() == EtatBateau::ARRIVE) {
            classement.push_back(bateau.get());
        }
    }

    std::sort(classement.begin(), classement.end(),
              [](const Bateau* a, const Bateau* b) {
                  return a->getTempsSecondes() < b->getTempsSecondes();
              });

    return classement;
}

std::optional<Classement> Course::calculerClassementCategorie(
    const Categorie* categorie) const {

    bool categorieInscrite = false;
    for (const auto& c : categories) {
        if (c.get() == categorie) {
            categorieInscrite = true;
        }
    }

    if (!categorieInscrite) {
        throw std::invalid_argument("Categorie inconnue dans cette course");
    }

    Classement classement;

    for (const auto& bateau : bateaux) {
        if (bateau->getCategorie() == categorie) {
            if (bateau->getEtat() == EtatBateau::EN_ATTENTE) {
                return std::nullopt;
            }

            if (bateau->getEtat() == EtatBateau::ARRIVE) {
                classement.push_back(bateau.get());
            }
        }
    }

    std::sort(classement.begin(), classement.end(),
              [](const Bateau* a, const Bateau* b) {
                  return a->getTempsSecondes() < b->getTempsSecondes();
              });

    return classement;
}

void Course::afficherClassement(const Classement& classement) const {
    if (classement.empty()) {
        std::cout << "Aucun bateau arrive.\n";
        return;
    }

    std::size_t rang = 0;

    for (std::size_t i = 0; i < classement.size(); i++) {
        // Les bateaux avec le meme temps gardent le meme rang.
        if (i == 0 ||
            classement[i]->getTempsSecondes() != classement[i - 1]->getTempsSecondes()) {
            rang = i + 1;
        }

        std::cout << rang << ". " << classement[i]->getNom()
                  << " : " << classement[i]->getTempsSecondes()
                  << " secondes\n";
    }
}

void Course::afficherVainqueursCategories() const {
    for (const auto& categorie : categories) {
        std::cout << "\nCategorie : " << categorie->getNom() << '\n';

        auto classement = calculerClassementCategorie(categorie.get());

        if (!classement.has_value()) {
            std::cout << "Resultats encore incomplets.\n";
        } else if (classement->empty()) {
            std::cout << "Aucun vainqueur : aucun bateau arrive.\n";
        } else {
            std::int64_t meilleurTemps = classement->front()->getTempsSecondes();

            for (const Bateau* bateau : *classement) {
                if (bateau->getTempsSecondes() != meilleurTemps) {
                    break;
                }

                std::cout << "Vainqueur : " << bateau->getNom() << '\n';
                bateau->getSkipper()->afficherCV();
            }
        }
    }
}

void Course::afficherMeilleursSponsors() const {
    std::vector<int> nombres;
    int maximum = 0;

    for (const auto& sponsor : sponsors) {
        int nombre = 0;

        for (const auto& bateau : bateaux) {
            const auto& sponsorsBateau = bateau->getSponsors();

            if (std::find(sponsorsBateau.begin(), sponsorsBateau.end(),
                          sponsor.get()) != sponsorsBateau.end()) {
                nombre++;
            }
        }

        nombres.push_back(nombre);
        if (nombre > maximum) {
            maximum = nombre;
        }
    }

    if (maximum == 0) {
        std::cout << "Aucun sponsor associe a un bateau inscrit.\n";
        return;
    }

    for (std::size_t i = 0; i < sponsors.size(); i++) {
        if (nombres[i] == maximum) {
            std::cout << sponsors[i]->getNom() << " : "
                      << maximum << " bateau(x)\n";
        }
    }
}