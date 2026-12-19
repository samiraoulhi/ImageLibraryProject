#ifndef IMAGE_H
#define IMAGE_H

#include <string>
#include <opencv2/opencv.hpp>

/**
 * @class Image
 * @brief Représente une image et permet de la charger et de l'afficher.
 *
 * Cette classe utilise OpenCV pour lire une image depuis un fichier,
 * stocker ses données dans une matrice et afficher son contenu.
 */
class Image {
private:
    std::string cheminFichier; ///< Chemin du fichier image.
    cv::Mat matrice;           ///< Matrice contenant les données de l'image.

public:
    /**
     * @brief Constructeur par défaut.
     */
    Image();

    /**
     * @brief Construit une image à partir du chemin d'un fichier.
     * @param chemin Chemin du fichier image.
     */
    explicit Image(const std::string& chemin);

    /**
     * @brief Charge l'image depuis le fichier indiqué.
     * @return true si le chargement réussit, false sinon.
     */
    bool charger();

    /**
     * @brief Affiche l'image dans une fenêtre OpenCV.
     */
    void afficher() const;

    /**
     * @brief Accède à la matrice contenant les données de l'image.
     * @return Référence constante vers la matrice OpenCV.
     */
    const cv::Mat& getMatrice() const;

    /**
     * @brief Vérifie si l'image a été correctement chargée.
     * @return true si la matrice contient une image, false sinon.
     */
    bool estChargee() const;
};

#endif