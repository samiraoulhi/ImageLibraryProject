cmake_minimum_required(VERSION 3.16)

project(ImageLibraryProject LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Recherche d'OpenCV
find_package(OpenCV REQUIRED COMPONENTS core imgcodecs highgui)

# Fichiers sources
add_executable(ImageLibraryProject
    src/main.cpp

    # Module Utilisateurs
    src/users/Utilisateur.cpp
    src/users/GestionUtilisateurs.cpp

    # Module Bibliothèque
    src/library/DescripteurImage.cpp
    src/library/Image.cpp
    src/library/Noeud.cpp
    src/library/Bibliotheque.cpp
)

# Dossiers des headers
target_include_directories(ImageLibraryProject PRIVATE
    ${PROJECT_SOURCE_DIR}/include
    ${OpenCV_INCLUDE_DIRS}
)

# Bibliothèques OpenCV
target_link_libraries(ImageLibraryProject PRIVATE
    ${OpenCV_LIBS}
)