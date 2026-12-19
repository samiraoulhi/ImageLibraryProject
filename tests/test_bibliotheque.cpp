#include "library/Bibliotheque.h"
#include <cassert>
#include <iostream>
#include "users/Utilisateur.h"
int main() {

    std::cout << "===== TEST BIBLIOTHEQUE =====\n";

    Bibliotheque b;

    DescripteurImage img1(
        "NASA", "Terre", 1, 5.0, 'L', "Satellite"
    );

    DescripteurImage img2(
        "ESA", "Mars", 2, 15.0, 'R', "Planete"
    );

    DescripteurImage img3(
        "CNES", "Lune", 3, 2.0, 'L', "Astronomie"
    );

    // Test ajout
    assert(b.ajouterImage(img1));
    assert(b.ajouterImage(img2));
    assert(b.ajouterImage(img3));
    assert(b.nombreImages() == 3);

    std::cout << "[OK] Ajout des images\n";

    // Test numéro unique
    assert(!b.ajouterImage(img1));

    std::cout << "[OK] Verification des doublons\n";

    // Test recherche
    assert(b.rechercherImage(2) != nullptr);
    assert(b.rechercherImage(10) == nullptr);

    std::cout << "[OK] Recherche des images\n";

    // Test modification
    assert(b.modifierImage(1, "Terre modifiee", 8.0, 'R', "Satellite"));

    std::cout << "[OK] Modification des images\n";

    // Test tri décroissant
    b.trierParCout();

    assert(b.rechercherImage(2)->getDescripteur().getCout() == 15.0);

    std::cout << "[OK] Tri par cout decroissant\n";

    // Test filtrage
    auto resultat = b.filtrerParCout(2.0, 10.0);

    assert(resultat.size() == 2);

    std::cout << "[OK] Filtrage par cout\n";

    // Test suppression
    assert(b.supprimerImage(3));
    assert(b.nombreImages() == 2);
    assert(!b.supprimerImage(3));

    std::cout << "[OK] Suppression des images\n";

    // Test sauvegarde
    assert(b.sauvegarder("data/libraries/test.txt"));

    std::cout << "[OK] Sauvegarde\n";

    // Test chargement
    Bibliotheque b2;

    assert(b2.charger("data/libraries/test.txt"));
    assert(b2.nombreImages() == 2);

    std::cout << "[OK] Chargement\n";

    std::cout << "\nTous les tests sont reussis !\n";
    // Test des droits d'accès
std::cout << "\n===== TEST DES DROITS D'ACCES =====\n";

Bibliotheque b3;

DescripteurImage libre(
    "NASA", "Image publique", 10, 5.0, 'L', "Satellite"
);

DescripteurImage restreinte(
    "ESA", "Image privee", 11, 15.0, 'R', "Planete"
);

b3.ajouterImage(libre);
b3.ajouterImage(restreinte);

Utilisateur u1("01-db-99", NiveauAcces::NIVEAU_1);
Utilisateur u2("02-ab-25", NiveauAcces::NIVEAU_2);
Utilisateur u3("99-zz-99", NiveauAcces::INCONNU);

assert(b3.consulterImages(u1).size() == 1);
assert(b3.consulterImages(u2).size() == 2);
assert(b3.consulterImages(u3).empty());

std::cout << "[OK] Niveau 1 : consultation des images L uniquement\n";
std::cout << "[OK] Niveau 2 : consultation des images L et R\n";
std::cout << "[OK] Inconnu : aucun accès\n";
return 0;
}
