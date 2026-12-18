#include "Image.h"
#include <iostream>

Image::Image()
    : cheminFichier(""), matrice() {
}

Image::Image(const std::string& cheminFichier)
    : cheminFichier(cheminFichier), matrice() {
}

bool Image::charger() {
    if (cheminFichier.empty()) {
        std::cerr << "Image::charger() : aucun chemin de fichier défini." << std::endl;
        return false;
    }

    matrice = cv::imread(cheminFichier, cv::IMREAD_UNCHANGED);

    if (matrice.empty()) {
        std::cerr << "Image::charger() : impossible de lire le fichier \""
                   << cheminFichier << "\"." << std::endl;
        return false;
    }

    return true;
}

bool Image::charger(const std::string& nouveauChemin) {
    cheminFichier = nouveauChemin;
    return charger();
}

void Image::afficher(const std::string& titreFenetre) const {
    if (matrice.empty()) {
        std::cerr << "Image::afficher() : aucune image chargée à afficher." << std::endl;
        return;
    }

    cv::imshow(titreFenetre, matrice);
    cv::waitKey(0);
}

const cv::Mat& Image::getMatrice() const {
    return matrice;
}

void Image::setMatrice(const cv::Mat& nouvelleMatrice) {
    matrice = nouvelleMatrice;
}

const std::string& Image::getCheminFichier() const {
    return cheminFichier;
}

void Image::setCheminFichier(const std::string& nouveauChemin) {
    cheminFichier = nouveauChemin;
}

bool Image::estChargee() const {
    return !matrice.empty();
}
