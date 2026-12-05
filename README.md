# TP4 - Jeu de la vie

Compilation :

    cmake -S . -B build
    cmake --build build
    ./build/JeuDeLaVie

Ou : `g++ -std=c++17 -Wall -Wextra Main.cpp Grille.cpp -o JeuDeLaVie`.

La grille utilise 0 (morte) et 1 (vivante). Les indices commencent a 0.
Le menu permet de reinitialiser la grille autant de fois que souhaite.
Les dimensions sont limitees a 1000 x 1000 dans le menu. Sur un tore de
moins de trois lignes ou colonnes, les huit directions sont comptees
avec multiplicite (convention de prolongement periodique).

Test manuel : grille 5 x 5 sans tore, liste de cases (1,2), (2,2), (3,2).
Apres une iteration, les cases (2,1), (2,2), (2,3) sont vivantes.
Apres deux iterations, le motif initial revient. Il y a 3 cellules
vivantes, soit 12 % de la grille.
