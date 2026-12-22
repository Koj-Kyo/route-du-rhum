#include "course.hpp"
#include <iostream>
#include <limits>
#include <memory>
#include <string>
#include <vector>


bool lireEntier(int& nombre) {
    if (std::cin >> nombre) {
        return true;
    }

    if (!std::cin.eof()) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Saisissez un nombre.\n";
    }

    return false;
}
int main() {
    Course course("Route du Rhum", 2026);
    std::vector<Categorie*> categories;
    std::vector<Skipper*> skippers;
    std::vector<Routeur*> routeurs;
    std::vector<Sponsor*> sponsors;
    std::vector<Bateau*> bateaux;

    int choix = -1;

    while (choix != 0) {
        std::cout << "\n--- Route du Rhum ---\n"
                  << "1. Ajouter une categorie\n"
                  << "2. Afficher les categories\n"
                  << "3. Ajouter un skipper\n"
                  << "4. Ajouter un routeur\n"
                  << "5. Ajouter un sponsor\n"
                  << "6. Inscrire un bateau\n"
                  << "7. Saisir un resultat\n"
                  << "8. Afficher les bateaux\n"
                  << "9. Afficher le classement absolu\n"
                  << "10. Afficher le classement d'une categorie\n"
                  << "11. Afficher les vainqueurs par categorie\n"
                  << "12. Afficher les meilleurs sponsors\n"
                  << "13. Ajouter un resultat au palmares d'un skipper\n"
                  << "0. Quitter\n"
                  << "Votre choix : ";

        if (!(std::cin >> choix)) {
            if (std::cin.eof()) {
                break;
            }
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Saisissez un nombre.\n";
            continue;
        }

        if (choix == 1) {
            std::string nom;
            std::string typeCoque;
            int minimum;
            int maximum;

            std::cout << "Nom : ";
            std::getline(std::cin >> std::ws, nom);

            std::cout << "Type de coque (mono ou multi) : ";
            std::getline(std::cin >> std::ws, typeCoque);

            std::cout << "Longueur minimale en mm : ";
            if (!(std::cin >> minimum)) {
                if (std::cin.eof()) {
                    break;
                }
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                std::cout << "Longueur invalide.\n";
                continue;
            }

            std::cout << "Longueur maximale en mm : ";
            if (!(std::cin >> maximum)) {
                if (std::cin.eof()) {
                    break;
                }
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                std::cout << "Longueur invalide.\n";
                continue;
            }

            if (minimum <= 0 || maximum < minimum) {
                std::cout << "Bornes invalides.\n";
                continue;
            }

            Categorie* categorie = course.ajouterCategorie(
                std::make_unique<Categorie>(nom, typeCoque, minimum, maximum));

            categories.push_back(categorie);
            std::cout << "Categorie ajoutee.\n";
        } else if (choix == 2) {
            if (categories.empty()) {
                std::cout << "Aucune categorie enregistree.\n";
            }

            for (const Categorie* categorie : categories) {
                categorie->afficher();
            }
        } else if (choix == 3) {
    std::string nom, prenom, adresse, telephone;
    std::string presentation, antecedents;
    int age;

    std::cout << "Nom : ";
    std::getline(std::cin >> std::ws, nom);
    std::cout << "Prenom : ";
    std::getline(std::cin >> std::ws, prenom);
    std::cout << "Adresse : ";
    std::getline(std::cin >> std::ws, adresse);
    std::cout << "Telephone : ";
    std::getline(std::cin >> std::ws, telephone);
    std::cout << "Age : ";

    if (!(std::cin >> age)) {
        if (std::cin.eof()) {
            break;
        }
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Age invalide.\n";
        continue;
    }

    if (age <= 0) {
        std::cout << "Age invalide.\n";
        continue;
    }

    std::cout << "Presentation : ";
    std::getline(std::cin >> std::ws, presentation);
    std::cout << "Antecedents medicaux (ou Aucun) : ";
    std::getline(std::cin >> std::ws, antecedents);

    Skipper* skipper = course.ajouterSkipper(
        std::make_unique<Skipper>(nom, prenom, adresse, telephone,
                                  age, presentation, antecedents));
    skippers.push_back(skipper);
    std::cout << "Skipper ajoute.\n";

} else if (choix == 4) {
    std::string nom, prenom, adresse, telephone, courses;

    std::cout << "Nom : ";
    std::getline(std::cin >> std::ws, nom);
    std::cout << "Prenom : ";
    std::getline(std::cin >> std::ws, prenom);
    std::cout << "Adresse : ";
    std::getline(std::cin >> std::ws, adresse);
    std::cout << "Telephone : ";
    std::getline(std::cin >> std::ws, telephone);
    std::cout << "Principales courses : ";
    std::getline(std::cin >> std::ws, courses);

    Routeur* routeur = course.ajouterRouteur(
        std::make_unique<Routeur>(nom, prenom, adresse, telephone, courses));
    routeurs.push_back(routeur);
    std::cout << "Routeur ajoute.\n";

} else if (choix == 5) {
    std::string nom, telephone, adresse, contact;

    std::cout << "Nom : ";
    std::getline(std::cin >> std::ws, nom);
    std::cout << "Telephone : ";
    std::getline(std::cin >> std::ws, telephone);
    std::cout << "Adresse : ";
    std::getline(std::cin >> std::ws, adresse);
    std::cout << "Nom du contact : ";
    std::getline(std::cin >> std::ws, contact);

    Sponsor* sponsor = course.ajouterSponsor(
        std::make_unique<Sponsor>(nom, telephone, adresse, contact));
    sponsors.push_back(sponsor);
    std::cout << "Sponsor ajoute.\n";
    
    } else if (choix == 6) {
    if (categories.empty() || skippers.empty() ||
        routeurs.empty() || sponsors.empty()) {
        std::cout << "Ajoutez d'abord une categorie, un skipper, "
                  << "un routeur et un sponsor.\n";
        continue;
    }

    std::string nom;
    int longueur, largeur, numero;

    std::cout << "Nom du bateau : ";
    if (!std::getline(std::cin >> std::ws, nom)) {
        break;
    }

    std::cout << "Longueur en mm : ";
    if (!lireEntier(longueur)) {
        if (std::cin.eof()) break;
        continue;
    }

    std::cout << "Largeur en mm : ";
    if (!lireEntier(largeur)) {
        if (std::cin.eof()) break;
        continue;
    }

    std::cout << "Categories :\n";
    for (std::size_t i = 0; i < categories.size(); i++) {
        std::cout << i + 1 << ". " << categories[i]->getNom() << '\n';
    }

    std::cout << "Numero de categorie : ";
    if (!lireEntier(numero)) {
        if (std::cin.eof()) break;
        continue;
    }
    if (numero < 1 || static_cast<std::size_t>(numero) > categories.size()) {
        std::cout << "Categorie inconnue.\n";
        continue;
    }
    Categorie* categorie = categories[numero - 1];

    std::cout << "Skippers :\n";
    for (std::size_t i = 0; i < skippers.size(); i++) {
        std::cout << i + 1 << ". " << skippers[i]->getPrenom()
                  << " " << skippers[i]->getNom() << '\n';
    }

    std::cout << "Numero de skipper : ";
    if (!lireEntier(numero)) {
        if (std::cin.eof()) break;
        continue;
    }
    if (numero < 1 || static_cast<std::size_t>(numero) > skippers.size()) {
        std::cout << "Skipper inconnu.\n";
        continue;
    }
    Skipper* skipper = skippers[numero - 1];

    auto bateau = std::make_unique<Bateau>(
        nom, longueur, largeur, categorie, skipper);

    std::cout << "Routeurs :\n";
    for (std::size_t i = 0; i < routeurs.size(); i++) {
        std::cout << i + 1 << ". " << routeurs[i]->getPrenom()
                  << " " << routeurs[i]->getNom() << '\n';
    }

    while (true) {
    std::cout << "Numero de routeur (0 pour terminer) : ";
    if (!lireEntier(numero)) {
        if (std::cin.eof()) break;
        continue;
    }
    if (numero == 0) break;

    if (numero > 0 &&
        static_cast<std::size_t>(numero) <= routeurs.size()) {
        if (!bateau->ajouterRouteur(routeurs[numero - 1])) {
            std::cout << "Routeur deja ajoute.\n";
        }
    } else {
        std::cout << "Routeur inconnu.\n";
    }
}

    if (std::cin.eof()) break;

    std::cout << "Sponsors :\n";
    for (std::size_t i = 0; i < sponsors.size(); i++) {
        std::cout << i + 1 << ". " << sponsors[i]->getNom() << '\n';
    }

   while (true) {
    std::cout << "Numero de sponsor (0 pour terminer) : ";
    if (!lireEntier(numero)) {
        if (std::cin.eof()) break;
        continue;
    }
    if (numero == 0) break;

    if (numero > 0 &&
        static_cast<std::size_t>(numero) <= sponsors.size()) {
        if (!bateau->ajouterSponsor(sponsors[numero - 1])) {
            std::cout << "Sponsor deja ajoute.\n";
        }
    } else {
        std::cout << "Sponsor inconnu.\n";
    }
}

    if (std::cin.eof()) break;

    Bateau* inscrit = course.ajouterBateau(bateau);

        if (inscrit != nullptr) {
        bateaux.push_back(inscrit);
        std::cout << "Bateau inscrit.\n";
    } else {
        std::cout << "Inscription refusee : verifiez les dimensions, "
                  << "les associations, le skipper et les routeurs.\n";
    }
} else if (choix == 7) {
    if (bateaux.empty()) {
        std::cout << "Aucun bateau inscrit.\n";
        continue;
    }

    for (std::size_t i = 0; i < bateaux.size(); i++) {
        std::cout << i + 1 << ". " << bateaux[i]->getNom() << '\n';
    }

    int numero;
    std::cout << "Numero du bateau : ";
    if (!lireEntier(numero)) {
        if (std::cin.eof()) break;
        continue;
    }

    if (numero < 1 || static_cast<std::size_t>(numero) > bateaux.size()) {
        std::cout << "Bateau inconnu.\n";
        continue;
    }

    Bateau* bateau = bateaux[numero - 1];

    int resultat;
    std::cout << "1. Arrivee\n2. Abandon\nVotre choix : ";
    if (!lireEntier(resultat)) {
        if (std::cin.eof()) break;
        continue;
    }

    bool enregistre = false;

    if (resultat == 1) {
        std::int64_t secondes;
        std::cout << "Temps de traversee en secondes : ";

        if (!(std::cin >> secondes)) {
            if (std::cin.eof()) break;
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Temps invalide.\n";
            continue;
        }

        enregistre = bateau->enregistrerArrivee(secondes);
    } else if (resultat == 2) {
        enregistre = bateau->enregistrerAbandon();
    } else {
        std::cout << "Choix inconnu.\n";
        continue;
    }

    if (enregistre) {
        std::cout << "Resultat enregistre.\n";
    } else {
        std::cout << "Resultat refuse : temps invalide "
                  << "ou resultat deja saisi.\n";
    }

} else if (choix == 8) {
    if (bateaux.empty()) {
        std::cout << "Aucun bateau inscrit.\n";
    }

    for (const Bateau* bateau : bateaux) {
        bateau->afficher();
        std::cout << '\n';
    } 
} else if (choix == 9) {
    auto classement = course.calculerClassementAbsolu();

    if (!classement) {
        std::cout << "Classement impossible : resultats incomplets.\n";
    } else {
        course.afficherClassement(*classement);

        std::cout << "Abandons :\n";
        bool abandon = false;
        for (const Bateau* bateau : bateaux) {
            if (bateau->getEtat() == EtatBateau::ABANDONNE) {
                std::cout << "- " << bateau->getNom() << '\n';
                abandon = true;
            }
        }
        if (!abandon) {
            std::cout << "Aucun.\n";
        }
    }

} else if (choix == 10) {
    if (categories.empty()) {
        std::cout << "Aucune categorie enregistree.\n";
        continue;
    }

    for (std::size_t i = 0; i < categories.size(); i++) {
        std::cout << i + 1 << ". " << categories[i]->getNom() << '\n';
    }

    int numero;
    std::cout << "Numero de categorie : ";
    if (!lireEntier(numero)) {
        if (std::cin.eof()) break;
        continue;
    }

    if (numero < 1 || static_cast<std::size_t>(numero) > categories.size()) {
        std::cout << "Categorie inconnue.\n";
        continue;
    }

    Categorie* categorie = categories[numero - 1];
    auto classement = course.calculerClassementCategorie(categorie);

    if (!classement) {
        std::cout << "Classement impossible : resultats incomplets.\n";
    } else {
        course.afficherClassement(*classement);

        std::cout << "Abandons :\n";
        bool abandon = false;
        for (const Bateau* bateau : bateaux) {
            if (bateau->getCategorie() == categorie &&
                bateau->getEtat() == EtatBateau::ABANDONNE) {
                std::cout << "- " << bateau->getNom() << '\n';
                abandon = true;
            }
        }
        if (!abandon) {
            std::cout << "Aucun.\n";
        }
    }

} else if (choix == 11) {
    course.afficherVainqueursCategories();

} else if (choix == 12) {
    course.afficherMeilleursSponsors();

} else if (choix == 13) {
    if (skippers.empty()) {
        std::cout << "Aucun skipper enregistre.\n";
        continue;
    }

    for (std::size_t i = 0; i < skippers.size(); i++) {
        std::cout << i + 1 << ". " << skippers[i]->getPrenom()
                  << " " << skippers[i]->getNom() << '\n';
    }

    int numero;
    std::cout << "Numero du skipper : ";
    if (!lireEntier(numero)) {
        if (std::cin.eof()) break;
        continue;
    }

    if (numero < 1 || static_cast<std::size_t>(numero) > skippers.size()) {
        std::cout << "Skipper inconnu.\n";
        continue;
    }

    std::string nomCourse;
    int annee;
    int rang;

    std::cout << "Nom de la course : ";
    if (!std::getline(std::cin >> std::ws, nomCourse)) {
        break;
    }

    std::cout << "Annee : ";
    if (!lireEntier(annee)) {
        if (std::cin.eof()) break;
        continue;
    }

    std::cout << "Classement : ";
    if (!lireEntier(rang)) {
        if (std::cin.eof()) break;
        continue;
    }

    if (annee <= 0 || rang <= 0) {
        std::cout << "Annee ou classement invalide.\n";
        continue;
    }

    skippers[numero - 1]->ajouterPalmares(Palmares(nomCourse, annee, rang));
    std::cout << "Resultat ajoute au palmares.\n";
}
else if (choix != 0) {
    std::cout << "Choix inconnu.\n";
}

  
}
  return 0;
}