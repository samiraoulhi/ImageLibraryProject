#include "library/Noeud.h"

// Constructeur
Noeud::Noeud(const DescripteurImage& descripteur)
    : descripteur(descripteur), suivant(nullptr) {
}

// Retourner le descripteur modifiable
DescripteurImage& Noeud::getDescripteur() {
    return descripteur;
}

// Retourner le descripteur en lecture seule
const DescripteurImage& Noeud::getDescripteur() const {
    return descripteur;
}

// Retourner le nœud suivant
Noeud* Noeud::getSuivant() const {
    return suivant;
}

// Définir le nœud suivant
void Noeud::definirSuivant(Noeud* nouveauSuivant) {
    suivant = nouveauSuivant;
}

