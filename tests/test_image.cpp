#include "library/Image.h"
#include <cassert>
#include <iostream>

int main() {

    std::cout << "===== TEST CLASSE IMAGE =====\n";

    Image image("data/images/test.jpg");

    assert(!image.estChargee());

    bool resultat = image.charger();

    assert(resultat);
    assert(image.estChargee());
    assert(!image.getMatrice().empty());

    std::cout << "[OK] Chargement de l'image avec OpenCV\n";
    std::cout << "[OK] Matrice cv::Mat non vide\n";

    std::cout << "\nTous les tests sont reussis !\n";

    return 0;
}
