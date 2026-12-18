#include "users/Utilisateur.h"
#include <regex>

Utilisateur::Utilisateur()
    : code(""), niveau(NiveauAcces::INCONNU) {
}

Utilisateur::Utilisateur(const std::string& code, NiveauAcces niveau)
    : code(code), niveau(niveau) {
}

bool Utilisateur::verifierFormatCode(const std::string& code) {
    const std::regex format("[0-9]{2}-[a-zA-Z]{2}-[0-9]{2}");
    return std::regex_match(code, format);
}

bool Utilisateur::identifier(const std::string& codeSaisi) {

    if (!verifierFormatCode(codeSaisi)) {
        niveau = NiveauAcces::INCONNU;
        code = "";
        return false;
    }

    if (codeSaisi == code && niveau != NiveauAcces::INCONNU) {
        return true;
    }

    niveau = NiveauAcces::INCONNU;
    return false;
}

bool Utilisateur::verifierDroits(const std::string& action) const {

    if (niveau == NiveauAcces::NIVEAU_1) {
        return action == "consulter";
    }

    if (niveau == NiveauAcces::NIVEAU_2) {
        return true;
    }

    return false;
}

bool Utilisateur::peutConsulterImage(char accesImage) const {

    if (niveau == NiveauAcces::NIVEAU_2) {
        return accesImage == 'L' || accesImage == 'R';
    }

    if (niveau == NiveauAcces::NIVEAU_1) {
        return accesImage == 'L';
    }

    return false;
}

std::string Utilisateur::getCode() const {
    return code;
}

NiveauAcces Utilisateur::getNiveau() const {
    return niveau;
}

void Utilisateur::definirNiveau(NiveauAcces nouveauNiveau) {
    niveau = nouveauNiveau;
}