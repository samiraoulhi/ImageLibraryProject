#ifndef IMAGE_H
#define IMAGE_H

#include <opencv2/opencv.hpp>
#include <string>

/**
 * @class Image
 * @brief Représente le contenu binaire (pixels) d'une image, chargé et affiché via OpenCV.
 *
 * Cette classe ne gère que le "contenu" de l'image (cf. cahier des charges, §1.1.1.a).
 * Les caractéristiques descriptives (titre, coût, accès, ...) sont portées séparément
 * par la classe DescripteurImage, qui référence une Image via son cheminFichier.
 */
class Image {
public:
    /**
     * @brief Construit une Image vide, sans fichier associé.
     */
    Image();

    /**
     * @brief Construit une Image associée à un chemin de fichier, sans la charger.
     * @param cheminFichier Chemin (relatif ou absolu) du fichier image sur le disque.
     */
    explicit Image(const std::string& cheminFichier);

    /**
     * @brief Charge en mémoire le fichier dont le chemin a déjà été défini.
     * @return true si le chargement a réussi, false sinon (chemin vide ou fichier illisible).
     */
    bool charger();

    /**
     * @brief Définit le chemin du fichier puis le charge en mémoire.
     * @param cheminFichier Chemin du fichier image à charger.
     * @return true si le chargement a réussi, false sinon.
     */
    bool charger(const std::string& cheminFichier);

    /**
     * @brief Affiche l'image dans une fenêtre OpenCV (bloquant jusqu'à une touche).
     * @param titreFenetre Titre de la fenêtre d'affichage.
     */
    void afficher(const std::string& titreFenetre = "Image") const;

    /**
     * @brief Accède à la matrice de pixels (lecture seule).
     * @return Référence constante vers la cv::Mat interne.
     */
    const cv::Mat& getMatrice() const;

    /**
     * @brief Remplace la matrice de pixels (utile après un traitement : voir TraitementImage).
     * @param matrice Nouvelle matrice de pixels.
     */
    void setMatrice(const cv::Mat& matrice);

    /**
     * @brief Retourne le chemin du fichier associé à cette image.
     */
    const std::string& getCheminFichier() const;

    /**
     * @brief Modifie le chemin du fichier associé (sans recharger automatiquement).
     */
    void setCheminFichier(const std::string& cheminFichier);

    /**
     * @brief Indique si une matrice de pixels valide est actuellement chargée.
     */
    bool estChargee() const;

private:
    std::string cheminFichier; ///< Chemin du fichier image sur le disque.
    cv::Mat matrice;           ///< Contenu (pixels) de l'image, chargé par OpenCV.
};

#endif // IMAGE_H
