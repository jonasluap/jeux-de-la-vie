# Version minimale de CMake requise.
cmake_minimum_required(VERSION 3.10)
# Nom du projet et langage utilisé.
project(JeuDeLaVie LANGUAGES CXX)
# Demander le standard C++17 au compilateur.
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
# Les deux fichiers .cpp sont compilés puis liés en un exécutable JeuDeLaVie.
# Debug : cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
#          cmake --build build
# Mémoire : valgrind --leak-check=full --track-origins=yes ./build/JeuDeLaVie
add_executable(JeuDeLaVie Main.cpp Grille.cpp)
