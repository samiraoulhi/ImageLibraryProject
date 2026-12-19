#include "library/DescripteurImage.h"
#include <cassert>
#include <iostream>

int main() {

    std::cout << "===== TEST DESCRIPTEUR IMAGE =====\n";

    DescripteurImage image(
        "Satellite",
        "Image de Toulouse",
        1,
        5.99,
        'L',
        "RGB"
    );

    assert(image.estValide());
    assert(image.getNumero() == 1);
    assert(image.getCout() == 5.99);
    assert(image.getAcces() == 'L');

    std::cout << "[OK] Creation du descripteur\n";

    DescripteurImage imageInvalide(
        "",
        "",
        -1,
        -5.0,
        'X',
        ""
    );

    assert(!imageInvalide.estValide());

    std::cout << "[OK] Verification des donnees invalides\n";

    image.modifier(
        "Nouvelle image",
        8.50,
        'R',
        "Niveaux de gris"
    );

    assert(image.getTitre() == "Nouvelle image");
    assert(image.getCout() == 8.50);
    assert(image.getAcces() == 'R');

    std::cout << "[OK] Modification du descripteur\n";

    std::cout << "\nTous les tests sont reussis !\n";

    return 0;
}
