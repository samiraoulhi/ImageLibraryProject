cmake_minimum_required(VERSION 3.16)

project(ImageLibraryProject LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(ImageLibraryProject
    src/main.cpp
    src/users/Utilisateur.cpp
    src/users/GestionUtilisateurs.cpp
)

target_include_directories(ImageLibraryProject PRIVATE
    ${PROJECT_SOURCE_DIR}/include
)