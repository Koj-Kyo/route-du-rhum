#ifndef PERSONNE_HPP
#define PERSONNE_HPP

#include <string>

class Personne {
protected:
    std::string nom;
    std::string prenom;
    std::string adresse;
    std::string telephone;

    void afficherInfos() const;

public:
    Personne(const std::string& nom, const std::string& prenom,
             const std::string& adresse, const std::string& telephone);

    virtual ~Personne() = default;

    std::string getNom() const;
    std::string getPrenom() const;
    std::string getAdresse() const;
    std::string getTelephone() const;

    virtual void afficher() const = 0;
};

#endif