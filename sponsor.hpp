#ifndef SPONSOR_HPP
#define SPONSOR_HPP

#include <string>

class Sponsor {
private:
    string nom;
    string telephone;
    string adresse;
    string nomContact;

public:
    Sponsor(const std::string& nom, const std::string& telephone,
            const std::string& adresse, const std::string& nomContact);

    std::string getNom() const;
    std::string getTelephone() const;
    std::string getAdresse() const;
    std::string getNomContact() const;

    void afficher() const;
};

#endif