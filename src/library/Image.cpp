#include "library/Image.h"

#include <iostream>

// Constructeur par défaut
Image::Image()
    : cheminFichier(""), matrice() {
}

// Constructeur avec chemin
Image::Image(const std::string& chemin)
    : cheminFichier(chemin), matrice() {
}

// Charger l'image depuis le disque
bool Image::charger() {

    matrice = cv::imread(cheminFichier, cv::IMREAD_COLOR);

    if (matrice.empty()) {
        std::cerr << "Erreur : impossible de charger l'image : "
                  << cheminFichier << std::endl;
        return false;
    }

    return true;
}

// Afficher l'image
void Image::afficher() const {

    if (matrice.empty()) {
        std::cerr << "Erreur : aucune image chargee." << std::endl;
        return;
    }

    cv::imshow("ImageLibraryProject", matrice);
    cv::waitKey(0);
    cv::destroyAllWindows();
}

// Retourner la matrice
const cv::Mat& Image::getMatrice() const {
    return matrice;
}

// Verifier si l'image est chargee
bool Image::estChargee() const {
    return !matrice.empty();
}
