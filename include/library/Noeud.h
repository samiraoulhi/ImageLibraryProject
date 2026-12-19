#ifndef NOEUD_H
#define NOEUD_H

#include "DescripteurImage.h"

/**
 * @class Noeud
 * @brief Représente un élément de la liste chaînée de la bibliothèque.
 *
 * Chaque nœud contient le descripteur d'une image et un pointeur
 * vers le nœud suivant.
 */
class Noeud {
private:
    DescripteurImage descripteur; ///< Descripteur de l'image stocké dans le nœud.
    Noeud* suivant;               ///< Pointeur vers le nœud suivant.

public:
    /**
     * @brief Construit un nœud à partir d'un descripteur d'image.
     * @param descripteur Descripteur de l'image à stocker.
     */
    explicit Noeud(const DescripteurImage& descripteur);

    /**
     * @brief Retourne une référence modifiable vers le descripteur.
     * @return Référence vers le descripteur de l'image.
     */
    DescripteurImage& getDescripteur();

    /**
     * @brief Retourne une référence constante vers le descripteur.
     * @return Référence constante vers le descripteur de l'image.
     */
    const DescripteurImage& getDescripteur() const;

    /**
     * @brief Retourne le pointeur vers le nœud suivant.
     * @return Pointeur vers le nœud suivant, ou nullptr si aucun.
     */
    Noeud* getSuivant() const;

    /**
     * @brief Définit le nœud suivant dans la liste chaînée.
     * @param nouveauSuivant Pointeur vers le nouveau nœud suivant.
     */
    void definirSuivant(Noeud* nouveauSuivant);
};

#endif