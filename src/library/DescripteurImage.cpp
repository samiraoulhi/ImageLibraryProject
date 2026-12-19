#include "library/DescripteurImage.h"

// Constructeur par defaut
DescripteurImage::DescripteurImage()
    : source(""),
      titre(""),
      numero(0),
      cout(0.0),
      acces('L'),
      caracteristique(""),
      cheminImage("") {
}

// Constructeur classique
DescripteurImage::DescripteurImage(
    const std::string& source,
    const std::string& titre,
    int numero,
    double cout,
    char acces,
    const std::string& caracteristique
)
    : source(source),
      titre(titre),
      numero(numero),
      cout(cout),
      acces(acces),
      caracteristique(caracteristique),
      cheminImage("") {
}

// Constructeur avec chemin de l'image
DescripteurImage::DescripteurImage(
    const std::string& source,
    const std::string& titre,
    int numero,
    double cout,
    char acces,
    const std::string& caracteristique,
    const std::string& cheminImage
)
    : source(source),
      titre(titre),
      numero(numero),
      cout(cout),
      acces(acces),
      caracteristique(caracteristique),
      cheminImage(cheminImage) {
}

// Getters
std::string DescripteurImage::getSource() const {
    return source;
}

std::string DescripteurImage::getTitre() const {
    return titre;
}

int DescripteurImage::getNumero() const {
    return numero;
}

double DescripteurImage::getCout() const {
    return cout;
}

char DescripteurImage::getAcces() const {
    return acces;
}

std::string DescripteurImage::getCaracteristique() const {
    return caracteristique;
}

std::string DescripteurImage::getCheminImage() const {
    return cheminImage;
}

// Modification des informations
void DescripteurImage::modifier(
    const std::string& nouveauTitre,
    double nouveauCout,
    char nouvelAcces,
    const std::string& nouvelleCaracteristique
) {
    titre = nouveauTitre;
    cout = nouveauCout;
    acces = nouvelAcces;
    caracteristique = nouvelleCaracteristique;
}

// Verification de validite
bool DescripteurImage::estValide() const {
    return numero > 0 &&
           cout >= 0.0 &&
           (acces == 'L' || acces == 'R') &&
           !source.empty() &&
           !titre.empty();
}