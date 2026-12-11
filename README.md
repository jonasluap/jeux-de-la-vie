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


## Compilation et vérification mémoire avec Valgrind

Valgrind analyse un **exécutable**, pas un fichier source `.cpp`.
Depuis la racine du dépôt, sur Ubuntu :

```bash
sudo apt install valgrind
g++ -std=c++17 -g -O0 -Wall -Wextra Main.cpp Grille.cpp -o JeuDeLaVie
./JeuDeLaVie
valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes ./JeuDeLaVie
```

Alternative avec CMake :

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build
valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes ./build/JeuDeLaVie
```

- `-g` : informations de débogage pour retrouver les fichiers et lignes.
- `-O0` : désactive les optimisations, ce qui facilite le diagnostic.
- `-Wall -Wextra` : avertissements du compilateur.
- `--leak-check=full` : détail des fuites et de leur origine.
- `--show-leak-kinds=all` : affiche toutes les catégories de blocs non libérés.
- `--track-origins=yes` : recherche l'origine des valeurs non initialisées.

Utiliser plusieurs fonctions du menu, puis quitter avec 0. Résultat attendu :

```text
All heap blocks were freed -- no leaks are possible
ERROR SUMMARY: 0 errors from 0 contexts
```

| Message | Interprétation et vérification |
|---|---|
| Invalid read | Lecture invalide : vérifier les indices, les bornes et la durée de vie de la mémoire. |
| Invalid write | Écriture invalide : vérifier notamment les conditions de boucle (`i < taille`). |
| Definitely lost | Bloc devenu inaccessible : vérifier la gestion de sa durée de vie. |
| Mismatched free / delete / delete[] | Libération incompatible avec l'allocation : new avec delete, new[] avec delete[]. |
| Conditional jump depends on uninitialised value(s) | Condition utilisant une valeur non initialisée : rechercher son origine. |
| Invalid free / delete / delete[] | Libération invalide, par exemple double libération. |

## Repères techniques

- Grille.hpp : déclaration de la classe, encapsulation, types et signatures.
- Grille.cpp : initialisations, voisinage, tore, évolution synchrone et statistiques.
- Main.cpp : validation de la saisie et menu.
- CMakeLists.txt : compilation et liaison des deux fichiers sources.
- Les vecteurs gèrent automatiquement leur mémoire (RAII) : aucun delete[] manuel.
- Une itération utilise une seconde grille pour conserver les valeurs de la génération précédente.
- Sur une grille de n lignes et m colonnes, une génération coûte O(n*m) en temps et O(n*m) en mémoire auxiliaire. Compter les voisins d'une cellule coûte O(1).

## Tests reproductibles

Après la compilation CMake, ces commandes alimentent automatiquement le menu
avec des saisies séparées par des retours à la ligne :

```bash
# Oscillateur : grille 5x5, sans tore, 3 cellules verticales,
# afficher, faire deux générations, statistiques, quitter.
printf '5\n5\n0\n5\n3\n1\n2\n2\n2\n3\n2\n6\n7\n7\n9\n0\n' | ./build/JeuDeLaVie

# Tore : quatre coins vivants, une génération, statistiques, quitter.
printf '5\n5\n1\n5\n4\n0\n0\n0\n4\n4\n0\n4\n4\n7\n9\n0\n' | ./build/JeuDeLaVie

# Vérification mémoire : initialisations, affichage, évolution et statistiques.
printf '5\n5\n0\n1\n2\n3\n4\n6\n7\n8\n5\n9\n0\n' | valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes ./build/JeuDeLaVie
```

Pour l'oscillateur, on attend 3 cellules vivantes (12 %) et le retour au motif initial
après deux générations. Pour les quatre coins sur le tore, on attend 4 cellules
vivantes (16 %) et un motif inchangé.
