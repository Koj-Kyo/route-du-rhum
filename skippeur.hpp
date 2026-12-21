#ifndef SKIPPER_HPP
#define SKIPPER_HPP

#include "Personne.hpp"
#include "Palmares.hpp"
#include <string>
#include <vector>

class Skipper : public Personne {
private:
    int age;
    std::string presentation;
    std::string antecedentsMedicaux;
    std::vector<Palmares> palmares;

public:
    Skipper(const std::string& nom, const std::string& prenom,
            const std::string& adresse, const std::string& telephone,
            int age, const std::string& presentation,
            const std::string& antecedentsMedicaux);

    int getAge() const;
    std::string getPresentation() const;
    std::string getAntecedentsMedicaux() const;
    const std::vector<Palmares>& getPalmares() const;

    void ajouterPalmares(const Palmares& p);
    void afficher() const override;
    void afficherCV() const;
};

#endif