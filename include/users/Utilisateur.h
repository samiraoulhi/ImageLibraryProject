#ifndef UTILISATEUR_H
#define UTILISATEUR_H

#include <string>

enum class NiveauAcces {
    INCONNU,
    NIVEAU_1,
    NIVEAU_2
};

class Utilisateur {
private:
    std::string code;
    NiveauAcces niveau;

public:
    // Constructeur
    Utilisateur();

    // Constructeur avec paramètres
    Utilisateur(const std::string& code, NiveauAcces niveau);

    // Vérification du format du code
    static bool verifierFormatCode(const std::string& code);

    // Identification
    bool identifier(const std::string& codeSaisi);

    // Vérification des droits
    bool verifierDroits(const std::string& action) const;

    // Vérification de l'accès à une image
    bool peutConsulterImage(char accesImage) const;

    // Getters
    std::string getCode() const;
    NiveauAcces getNiveau() const;

    // Setter
    void definirNiveau(NiveauAcces nouveauNiveau);
};

#endif