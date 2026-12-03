# BSQ — Le plus grand carré (projet final de la Piscine C)

Ce dossier contient tout ce qu'il faut pour **faire BSQ toi-même** :

| Élément | Rôle |
|---|---|
| `en.subject.pdf` | Le sujet officiel (v9.2) |
| `README.md` | Ce guide, étape par étape |
| [`EXPLICATION.md`](EXPLICATION.md) | Explication courte de tout le code et du Makefile, ligne par ligne |
| `maps/valid/` | Cartes correctes + la sortie attendue (`.expected`) |
| `maps/invalid/` | Cartes fausses : la sortie attendue est toujours `map error` |
| `tools/run_tests.sh` | Lance ton `./bsq` sur toutes les cartes et compare |
| `tools/gen_map.pl` | Le générateur de cartes du sujet (pour les grosses cartes) |
| `.gitignore` | Empêche de pousser les `.o` et le binaire `bsq` |
| `Makefile`, `includes/`, `srcs/` | **La solution complète de référence** (voir [Le code de référence](#le-code-de-référence)) |

Le guide te dit quoi écrire, dans quel ordre, et comment vérifier chaque étape avant de passer
à la suivante. Le code complet est fourni pour que tu puisses **comparer** ton travail : essaie
d'abord chaque étape toi-même, puis regarde le fichier correspondant.

---

## Sommaire

0. [Comprendre le sujet en 2 minutes](#étape-0--comprendre-le-sujet-en-2-minutes)
1. [Comprendre l'algorithme (le cœur du projet)](#étape-1--comprendre-lalgorithme)
2. [Organiser les fichiers](#étape-2--organiser-les-fichiers)
3. [Écrire le Makefile (expliqué ligne par ligne)](#étape-3--écrire-le-makefile)
4. [Le header `bsq.h`](#étape-4--le-header-bsqh)
5. [Les petites fonctions utilitaires](#étape-5--les-fonctions-utilitaires)
6. [Lire un fichier entier avec `read`](#étape-6--lire-tout-le-fichier-avec-read)
7. [Analyser la première ligne](#étape-7--analyser-la-première-ligne-len-tête)
8. [Découper et valider la carte](#étape-8--découper-et-valider-la-carte)
9. [Trouver le plus grand carré](#étape-9--trouver-le-plus-grand-carré)
10. [Afficher le résultat](#étape-10--afficher-le-résultat)
11. [Le `main` : plusieurs fichiers et l'entrée standard](#étape-11--le-main)
12. [Libérer la mémoire](#étape-12--libérer-la-mémoire)
13. [Tester](#étape-13--tester)
14. [Vérifier la Norme](#étape-14--vérifier-la-norme)
15. [Pousser sur Git](#étape-15--pousser-sur-git)
16. [Préparer l'évaluation](#étape-16--préparer-lévaluation)
17. [Le code de référence](#le-code-de-référence)

---

## Étape 0 — Comprendre le sujet en 2 minutes

On te donne un fichier comme celui-ci :

```
9.ox
...........................
....o......................
............o..............
...........................
....o......................
...............o...........
...........................
......o..............o.....
..o.......o................
```

**La première ligne** (l'« en-tête ») se lit ainsi :

```
9   .   o   x
│   │   │   └── caractère "plein"    : celui qu'on écrit pour dessiner le carré
│   │   └────── caractère "obstacle" : on ne peut pas mettre le carré dessus
│   └────────── caractère "vide"     : case libre
└────────────── nombre de lignes de la carte
```

Les **3 derniers caractères** de la ligne sont toujours vide/obstacle/plein.
**Tout ce qui est devant** est le nombre de lignes. Donc `123.ox` = 123 lignes.
Et `31o2` = 3 lignes, vide=`1`, obstacle=`o`, plein=`2` (oui, un chiffre peut être un caractère !).

**Ton programme doit** trouver le plus grand carré qui ne contient que des cases vides,
le remplir avec le caractère « plein », et afficher la carte :

```
.....xxxxxxx...............
....oxxxxxxx...............
.....xxxxxxxo..............
.....xxxxxxx...............
....oxxxxxxx...............
.....xxxxxxx...o...........
.....xxxxxxx...............
......o..............o.....
..o.......o................
```

(7 lignes × 7 colonnes : c'est bien un carré, même si à l'écran ça a l'air d'un rectangle.)

**Les règles à retenir :**

- Programme : `bsq`. Fonctions autorisées : `open`, `close`, `read`, `write`, `malloc`, `free`, `exit`. **Rien d'autre** (pas de `printf`, pas de `realloc`, pas de `strlen` de la libc…).
- Compilation avec `cc -Wall -Wextra -Werror`, via un **Makefile qui ne relink pas**.
- `./bsq f1 f2 f3` : traite chaque fichier, avec **une ligne vide entre deux résultats**.
- `./bsq` sans argument : lit **une** carte sur l'entrée standard (`./bsq < carte` ou `cat carte | ./bsq`).
- Carte invalide (ou fichier illisible) → afficher `map error\n` sur la **sortie standard**, puis passer au fichier suivant.
- S'il y a plusieurs plus grands carrés de même taille : prendre **le plus haut**, et à égalité **le plus à gauche**.

**Une carte est valide si :**

1. La première ligne = un nombre positif (> 0, qui tient dans un `int`) suivi de 3 caractères **imprimables** et **tous différents**, puis `\n`.
2. Il y a exactement autant de lignes que le nombre annoncé.
3. Toutes les lignes ont la même longueur, au moins 1 caractère.
4. Chaque ligne finit par `\n` (y compris la dernière).
5. La carte ne contient que les caractères « vide » et « obstacle » (le caractère « plein » n'a rien à faire dans la carte d'origine).

Si une seule de ces conditions est fausse → `map error`.

---

## Étape 1 — Comprendre l'algorithme

> Prends le temps de faire cette étape **sur papier**. Si tu la comprends, tout le reste n'est que de la plomberie.

### L'idée naïve (à ne pas faire)

Pour chaque case, essayer des carrés de taille 1, 2, 3… et vérifier toutes leurs cases.
Ça marche, mais c'est beaucoup trop lent sur une carte de 10 000 × 10 000 : l'évaluation
teste des grosses cartes et ton programme doit répondre en quelques secondes.

### La bonne idée : la programmation dynamique

On construit un tableau d'entiers `t` de la même taille que la carte.
`t[i][j]` = **taille du plus grand carré dont le coin en bas à droite est la case (i, j)**.

La règle de calcul :

```
si la case (i, j) est un obstacle :
    t[i][j] = 0
sinon si i == 0 ou j == 0 (première ligne ou première colonne) :
    t[i][j] = 1
sinon :
    t[i][j] = 1 + minimum( t[i-1][j],     ← la case au-dessus
                           t[i][j-1],     ← la case à gauche
                           t[i-1][j-1] )  ← la case en diagonale haut-gauche
```

**Pourquoi le minimum ?** Pour agrandir un carré jusqu'à (i, j), il faut que le carré
au-dessus, celui à gauche et celui en diagonale soient tous assez grands.
Le plus petit des trois est celui qui « bloque ».

### Exemple à la main

Carte (`o` = obstacle) :

```
. . . o
. . . .
. . . .
o . . .
```

Tableau `t` rempli ligne par ligne, de gauche à droite :

```
1 1 1 0
1 2 2 1
1 2 3 2
0 1 2 3
```

Regarde la case ligne 2, colonne 2 : au-dessus = 2, à gauche = 2, diagonale = 2 → min = 2 → 2 + 1 = **3**.
Le maximum est **3**, atteint d'abord en (ligne 2, colonne 2).
Le carré va donc de (2-3+1, 2-3+1) = (0, 0) à (2, 2) :

```
x x x o
x x x .
x x x .
o . . .
```

### La règle « le plus haut, puis le plus à gauche »

Pendant que tu remplis `t`, garde en mémoire `best_size`, `best_i`, `best_j`.
Tu ne mets à jour que si la nouvelle valeur est **strictement plus grande** (`>`, pas `>=`).
Comme tu parcours de haut en bas et de gauche à droite, le premier carré trouvé avec la
taille maximale est automatiquement le plus haut puis le plus à gauche. Avec `>=`, tu prendrais
le dernier → faux. Le test `maps/valid/06_tie_top_left` vérifie exactement ça.

### Économiser la mémoire (important pour les grosses cartes)

Un tableau `int` de 10 000 × 10 000 = 400 Mo. Trop !
Remarque : pour calculer une ligne, tu n'as besoin **que de la ligne précédente**.
Garde donc seulement **deux lignes** d'entiers (`prev` et `cur`), puis échange-les à chaque ligne.
Commence par la version simple (tableau complet) si tu veux, puis optimise une fois que tous les tests passent.

**Cas où il n'y a aucun carré** (toute la carte est en obstacles) : `best_size` reste 0,
tu affiches la carte telle quelle. Ce n'est pas une erreur.

---

## Étape 2 — Organiser les fichiers

Crée cette structure dans `bsq/` (les noms sont des suggestions, tu peux les changer) :

```
bsq/
├── Makefile
├── includes/
│   └── bsq.h          ← structure, prototypes
└── srcs/
    ├── main.c         ← boucle sur les fichiers, stdin, lignes vides
    ├── read_file.c    ← lire tout un fd dans une chaîne
    ├── parse_header.c ← lire "9.ox"
    ├── parse_map.c    ← découper les lignes + valider
    ├── solve.c        ← l'algorithme
    ├── print.c        ← afficher la carte / "map error"
    └── utils.c        ← ft_strlen, ft_putstr, etc.
```

Pourquoi plusieurs fichiers ? La Norme autorise **5 fonctions maximum par fichier** et
**25 lignes maximum par fonction**. Découper dès le début t'évite de tout réorganiser à la fin.

```bash
cd bsq
mkdir -p includes srcs
touch Makefile includes/bsq.h srcs/main.c srcs/read_file.c srcs/parse_header.c \
      srcs/parse_map.c srcs/solve.c srcs/print.c srcs/utils.c
```

---

## Étape 3 — Écrire le Makefile

C'est souvent ici qu'on perd des points bêtement. On va le construire en comprenant chaque ligne.

### 3.1 À quoi sert un Makefile ?

Sans Makefile, tu taperais à chaque fois :

```bash
cc -Wall -Wextra -Werror -I includes srcs/main.c srcs/read_file.c ... -o bsq
```

Le Makefile écrit cette commande pour toi, et surtout il **ne recompile que ce qui a changé**.
Tu tapes juste `make`.

### 3.2 Comment `make` raisonne : cible, dépendances, recette

Un Makefile est une liste de **règles** :

```make
cible: dépendances
	recette
```

- **cible** : le fichier qu'on veut obtenir (ex. `bsq`, ou `srcs/main.o`).
- **dépendances** : les fichiers dont la cible a besoin.
- **recette** : la commande à lancer pour fabriquer la cible.
  ⚠️ La ligne de recette doit commencer par **une vraie tabulation**, pas des espaces.
  Sinon : `Makefile:5: *** missing separator. Stop.`

`make` compare les **dates de modification** : si la cible existe et qu'elle est plus récente
que toutes ses dépendances, il ne fait rien. Sinon il lance la recette.

### 3.3 La compilation en deux temps : `.c` → `.o` → `bsq`

1. **Compilation** : chaque `.c` devient un `.o` (fichier objet) avec `cc -c fichier.c -o fichier.o`.
2. **Édition de liens (link)** : tous les `.o` sont assemblés en un exécutable `bsq`.

Pourquoi deux temps ? Si tu modifies seulement `solve.c`, `make` recompile seulement `solve.o`,
puis refait le lien. Les autres `.o` sont réutilisés.

### 3.4 Le Makefile complet

```make
NAME	= bsq

CC		= cc
CFLAGS	= -Wall -Wextra -Werror
INC		= -I includes

SRCS	= srcs/main.c \
		  srcs/read_file.c \
		  srcs/parse_header.c \
		  srcs/parse_map.c \
		  srcs/solve.c \
		  srcs/print.c \
		  srcs/utils.c

OBJS	= $(SRCS:.c=.o)

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME)

%.o: %.c includes/bsq.h
	$(CC) $(CFLAGS) $(INC) -c $< -o $@

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
```

### 3.5 Explication ligne par ligne

**Les variables** (on les lit ensuite avec `$(NOM)`) :

| Ligne | Explication |
|---|---|
| `NAME = bsq` | Le nom de l'exécutable demandé par le sujet. |
| `CC = cc` | Le compilateur imposé par le sujet. |
| `CFLAGS = -Wall -Wextra -Werror` | Les options obligatoires. `-Wall` et `-Wextra` activent presque tous les avertissements, `-Werror` transforme chaque avertissement en erreur : le moindre warning empêche la compilation. |
| `INC = -I includes` | Dit au compilateur de chercher les `#include "bsq.h"` dans le dossier `includes/`. |
| `SRCS = ...` | La liste de **tous** tes `.c`, écrits un par un. Le `\` en fin de ligne veut dire « la liste continue à la ligne suivante ». ⚠️ À 42, les jokers comme `$(wildcard srcs/*.c)` ou `*.c` sont interdits dans le Makefile : liste les fichiers à la main. |
| `OBJS = $(SRCS:.c=.o)` | Remplace `.c` par `.o` dans chaque nom : `srcs/main.c` devient `srcs/main.o`, etc. C'est la liste des fichiers objets à fabriquer. |

**Les règles :**

| Règle | Explication |
|---|---|
| `all: $(NAME)` | La **première règle** du fichier est celle que `make` lance quand tu tapes juste `make`. `all` dit simplement : « je veux `bsq` ». |
| `$(NAME): $(OBJS)` | Pour fabriquer `bsq`, il faut tous les `.o`. `make` va donc d'abord fabriquer chaque `.o` manquant ou périmé. |
| `$(CC) $(CFLAGS) $(OBJS) -o $(NAME)` | L'édition de liens : assemble les `.o` en `bsq`. Cette ligne ne s'exécute **que si** un `.o` est plus récent que `bsq` (ou si `bsq` n'existe pas). |
| `%.o: %.c includes/bsq.h` | Une **règle générique** : « n'importe quel `X.o` se fabrique à partir de `X.c` ». On ajoute `includes/bsq.h` en dépendance pour que tout soit recompilé si tu modifies le header (sinon tu pourrais avoir des `.o` compilés avec une ancienne structure → bugs très bizarres). |
| `$(CC) $(CFLAGS) $(INC) -c $< -o $@` | `-c` = compiler sans faire le lien. `$<` = **la première dépendance** (le `.c`). `$@` = **la cible** (le `.o`). Pour `srcs/solve.o`, ça donne : `cc -Wall -Wextra -Werror -I includes -c srcs/solve.c -o srcs/solve.o`. |
| `clean:` | Supprime les `.o`. `rm -f` : `-f` évite une erreur si les fichiers n'existent pas déjà. |
| `fclean: clean` | Lance d'abord `clean` (c'est sa dépendance), puis supprime aussi l'exécutable `bsq`. « f » = full. |
| `re: fclean all` | Tout supprimer puis tout recompiler. Utile pour repartir de zéro. |
| `.PHONY: all clean fclean re` | Dit à `make` que ces noms ne sont **pas des fichiers**. Sans ça, si un fichier nommé `clean` existait dans le dossier, `make clean` dirait « clean is up to date » et ne ferait rien. |

### 3.6 C'est quoi « ne pas relink » ?

Le sujet dit : *« Your Makefile must not relink »*. Ça veut dire :
**si rien n'a changé, un deuxième `make` ne doit RIEN recompiler ni relier.**

Teste-le :

```bash
make        # compile tout : tu vois des lignes "cc ..."
make        # doit afficher : make: Nothing to be done for 'all'.
```

Si le deuxième `make` relance la ligne `cc ... -o bsq`, ton Makefile relink → note de 0 possible.
Ça arrive typiquement quand :

- la règle `$(NAME)` dépend d'une cible `.PHONY` (par ex. `$(NAME): all` ou `$(NAME): clean`) ;
- le nom dans `NAME` ne correspond pas au fichier réellement produit par `-o` ;
- tu compiles directement les `.c` dans la règle `$(NAME)` (`cc $(SRCS) -o bsq`) : ça fonctionne, mais
  il n'y a plus de `.o`, donc `make` ne peut pas savoir ce qui a changé.

Autres tests à faire :

```bash
touch srcs/solve.c && make   # ne doit recompiler QUE solve.o, puis relier bsq
touch includes/bsq.h && make # doit tout recompiler (tous les .o dépendent du header)
make clean && ls srcs        # plus aucun .o
make fclean && ls            # plus de bsq
make re                      # tout est reconstruit
```

### 3.7 Pièges fréquents

- **Espaces au lieu d'une tabulation** devant les recettes → `missing separator`. Dans VS Code, regarde en bas à droite : si c'est « Espaces : 4 », clique et choisis « Indenter avec des tabulations » pour ce fichier.
- **Oublier un `.c` dans `SRCS`** → erreur au lien : `undefined reference to 'ma_fonction'`.
- **Oublier `-I includes`** → `fatal error: bsq.h: No such file or directory`.

Tant que tes `.c` sont vides, `make` va échouer au lien (`undefined reference to 'main'`).
C'est normal : écris un `main` minimal (`int main(void) { return (0); }`) pour vérifier le Makefile tout de suite.

---

## Étape 4 — Le header `bsq.h`

Le header contient : la protection contre la double inclusion, les `#include`, la structure, les prototypes.

Structure conseillée pour représenter une carte :

```c
typedef struct s_map
{
	int		rows;     // nombre de lignes (lu dans l'en-tête)
	int		cols;     // longueur d'une ligne
	char	empty;    // caractère vide
	char	obstacle; // caractère obstacle
	char	full;     // caractère plein
	char	**grid;   // grid[i] = la ligne i (sans le '\n')
}	t_map;
```

Et une petite structure pour le résultat :

```c
typedef struct s_square
{
	int	size;
	int	row;  // ligne du coin en bas à droite
	int	col;  // colonne du coin en bas à droite
}	t_square;
```

Squelette du fichier :

```c
#ifndef BSQ_H
# define BSQ_H

# include <unistd.h>   // read, write, close
# include <stdlib.h>   // malloc, free, exit
# include <fcntl.h>    // open, O_RDONLY

// tes typedef ici

// tes prototypes ici, par ex. :
// int		ft_strlen(char *str);
// char	*read_all(int fd);
// ...

#endif
```

Règles de Norme pour les headers : `# include` et `# define` prennent un espace après `#` quand ils
sont à l'intérieur du `#ifndef`, les `typedef struct` s'écrivent `s_nom` / `t_nom`.

---

## Étape 5 — Les fonctions utilitaires

Comme la libc est interdite (sauf les 7 fonctions), réécris ce dont tu as besoin dans `utils.c` :

- `int ft_strlen(char *s)` — longueur d'une chaîne.
- `void ft_putstr(char *s)` — `write(1, s, ft_strlen(s))`.
- `void ft_puterr(void)` — affiche `"map error\n"` sur la sortie **standard** (fd 1, comme le dit le sujet).

Tu as déjà écrit ces fonctions dans les modules C00 à C04 : réutilise-les.

---

## Étape 6 — Lire tout le fichier avec `read`

**Objectif :** une fonction `char *read_all(int fd)` qui renvoie tout le contenu du fichier dans
une seule chaîne terminée par `'\0'` (ou `NULL` en cas d'erreur).

**Problème :** on ne connaît pas la taille du fichier à l'avance, et `realloc` est interdit.

**Méthode :**

1. Alloue un buffer de capacité, par exemple, 4096 octets (+1 pour le `'\0'`).
2. Boucle : `ret = read(fd, buf + len, capacité - len)`.
   - `ret > 0` → `len += ret`.
   - `ret == 0` → fin du fichier, on sort.
   - `ret < 0` → erreur (fichier illisible, dossier…) → libère et renvoie `NULL`.
3. Si `len == capacité` : le buffer est plein. Fais ton propre « realloc » :
   alloue un nouveau buffer **deux fois plus grand**, copie les `len` octets, libère l'ancien.
4. À la fin, `buf[len] = '\0'`.

**Pourquoi doubler et pas ajouter 4096 ?** Pour un fichier de 100 Mo, ajouter 4096 à chaque fois
oblige à recopier tout le buffer ~25 000 fois. En doublant, ~15 fois suffisent.

**Attention au `'\0'`** : un fichier peut en théorie contenir un octet nul. Garde aussi `len` (la vraie
taille) et sers-toi de lui plutôt que de `ft_strlen` si tu veux être robuste. Un octet nul n'est
pas imprimable, donc la carte sera de toute façon invalide.

**Test de l'étape :** dans `main`, ouvre un fichier (`open(argv[1], O_RDONLY)`), appelle `read_all`,
affiche le résultat avec `ft_putstr`. La sortie doit être identique à `cat fichier`.

```bash
make && ./bsq maps/valid/01_subject_example | diff - maps/valid/01_subject_example && echo PAREIL
```

---

## Étape 7 — Analyser la première ligne (l'en-tête)

**Objectif :** `int parse_header(char *content, t_map *map)` qui remplit `rows`, `empty`, `obstacle`,
`full` et renvoie 1 si c'est valide, 0 sinon.

**Pas à pas :**

1. Cherche le premier `'\n'`. S'il n'y en a pas → invalide. Appelle `len` la longueur de la ligne (sans le `\n`).
2. Si `len < 4` → invalide (il faut au moins 1 chiffre + 3 caractères).
3. Les 3 caractères : `empty = line[len - 3]`, `obstacle = line[len - 2]`, `full = line[len - 1]`.
4. Vérifie qu'ils sont **imprimables** (code ASCII entre 32 et 126 inclus) et **tous différents** deux à deux.
5. Les caractères de `0` à `len - 4` doivent être **uniquement des chiffres** (pas de `+`, pas de `-`, pas d'espace).
6. Convertis-les en nombre, en vérifiant le **dépassement** : avant de faire `n = n * 10 + chiffre`,
   vérifie que `n > (2147483647 - chiffre) / 10` n'est pas vrai, sinon → invalide.
   (Astuce plus simple : calcule dans un `long` et arrête dès que ça dépasse 2147483647.)
7. Si `n == 0` → invalide (« positive number »).

**Tests de l'étape :** les cartes `invalid/02` à `invalid/06`, `14`, `15`, `16` testent l'en-tête.
`valid/09_digit_chars` (`31o2`) et `valid/10_space_empty` (`3 #X`) vérifient que tu prends bien
**les 3 derniers caractères**, même si ce sont des chiffres ou des espaces.

---

## Étape 8 — Découper et valider la carte

**Objectif :** `int parse_map(char *content, t_map *map)` qui remplit `cols` et `grid`, et renvoie 0 si c'est invalide.

**Pas à pas :**

1. Place-toi juste après le `'\n'` de l'en-tête.
2. Alloue `grid` : un tableau de `rows` pointeurs.
3. Pour chaque ligne `i` de `0` à `rows - 1` :
   - Si tu es à la fin du contenu (`'\0'`) → il manque des lignes → invalide.
   - Mesure la longueur jusqu'au prochain `'\n'`. Si aucun `'\n'` trouvé → invalide (la dernière ligne doit aussi finir par `\n`).
   - Ligne 0 : `cols = cette longueur`. Si `cols == 0` → invalide (ligne vide).
   - Autres lignes : longueur différente de `cols` → invalide.
   - Chaque caractère doit être `empty` ou `obstacle`. Sinon → invalide (ça inclut le caractère `full`).
   - `grid[i]` peut **pointer directement dans le contenu** (pas besoin de copier) : remplace le `'\n'` par `'\0'`. C'est rapide et économise la mémoire.
4. Après la dernière ligne, il doit rester **exactement rien** (`'\0'`). S'il reste du texte → trop de lignes → invalide.

**Tests de l'étape :** `invalid/07` à `invalid/13`. À ce stade, fais afficher `OK` ou `map error` par
ton `main` et vérifie que chaque carte invalide donne `map error` et chaque carte valide `OK`.

---

## Étape 9 — Trouver le plus grand carré

**Objectif :** `t_square solve(t_map *map)`.

Applique l'algorithme de l'[étape 1](#étape-1--comprendre-lalgorithme) :

1. Alloue deux tableaux de `cols` entiers : `prev` et `cur` (mets `prev` à 0 au départ).
2. Pour chaque ligne `i`, pour chaque colonne `j` :
   - obstacle → `cur[j] = 0` ;
   - sinon, `i == 0` ou `j == 0` → `cur[j] = 1` ;
   - sinon → `cur[j] = 1 + min3(prev[j], cur[j - 1], prev[j - 1])`.
   - Si `cur[j] > best.size` (strictement !) → `best = {cur[j], i, j}`.
3. À la fin de la ligne, échange les pointeurs `prev` et `cur` (pas besoin de copier).
4. Libère les deux tableaux, renvoie `best`.

Écris `min3` dans une petite fonction à part : la Norme interdit les ternaires `? :` et tu
gagneras des lignes.

**Puis remplis le carré** dans `grid` :
les lignes vont de `best.row - best.size + 1` à `best.row`,
les colonnes de `best.col - best.size + 1` à `best.col`.
Mets `map->full` dans chacune de ces cases. Si `best.size == 0`, il n'y a rien à faire.

---

## Étape 10 — Afficher le résultat

Pour chaque ligne : `write(1, grid[i], cols)` puis `write(1, "\n", 1)`.

**Performance :** un `write` par ligne, c'est correct. Un `write` **par caractère**, c'est des
millions d'appels système sur une grosse carte : beaucoup trop lent. Encore mieux : comme tu as
remplacé les `'\n'` par des `'\0'` à l'étape 8, tu peux remettre les `'\n'` et écrire toute la carte
d'un coup avec un seul `write`.

---

## Étape 11 — Le `main`

Logique générale :

```
fonction traiter(fd) :
    contenu = read_all(fd)
    si contenu == NULL ou en-tête invalide ou carte invalide :
        afficher "map error\n"
    sinon :
        résoudre, remplir, afficher
    tout libérer

main(argc, argv) :
    si argc == 1 :
        traiter(0)                 ← 0 = entrée standard
    sinon pour i de 1 à argc - 1 :
        si i > 1 : afficher "\n"   ← ligne vide ENTRE deux résultats (pas avant le premier, pas après le dernier)
        fd = open(argv[i], O_RDONLY)
        si fd < 0 : afficher "map error\n"
        sinon : traiter(fd), close(fd)
    return 0
```

Points importants :

- Un fichier qui n'existe pas → `map error`, et on **continue** avec les suivants (pas de `exit`).
- La ligne vide se met aussi entre deux `map error`.
- Avec `./bsq < carte`, `argc == 1` et la carte arrive par le fd 0 : ton `read_all` fonctionne
  exactement pareil, c'est tout l'intérêt de lire un `fd`.

---

## Étape 12 — Libérer la mémoire

Chaque `malloc` doit avoir son `free`, **y compris dans les chemins d'erreur** (une carte invalide à
la ligne 500 doit libérer ce qui a été alloué avant). Liste de ce qui est alloué pour une carte :

- le contenu lu (`read_all`) ;
- le tableau `grid` (et les lignes, si tu les as copiées) ;
- `prev` et `cur` dans `solve`.

Si un `malloc` renvoie `NULL`, traite-le comme une erreur (`map error`) au lieu de planter.

Vérification (sous Linux, à 42) :

```bash
valgrind --leak-check=full ./bsq maps/valid/01_subject_example maps/invalid/09_lines_diff_length
```

Tu dois voir `All heap blocks were freed -- no leaks are possible`.

---

## Étape 13 — Tester

### Les tests fournis

```bash
cd bsq
make
bash tools/run_tests.sh
```

Le script lance `./bsq` sur chaque carte de `maps/valid/` et `maps/invalid/`, compare avec le
fichier `.expected`, puis teste la lecture sur l'entrée standard, plusieurs fichiers d'affilée et un
fichier inexistant. En cas d'échec, il affiche la sortie attendue et la tienne.

Ce que couvrent les cartes :

| Carte | Ce qu'elle teste |
|---|---|
| `valid/01_subject_example` | L'exemple exact du sujet |
| `valid/02`, `03` | Carte d'une seule case (vide / obstacle) |
| `valid/04_all_obstacles` | Aucun carré possible → la carte s'affiche inchangée |
| `valid/05_all_empty` | Carte rectangulaire sans obstacle |
| `valid/06_tie_top_left` | Deux carrés de même taille → le plus haut / plus à gauche |
| `valid/07`, `08` | Une seule ligne / une seule colonne |
| `valid/09_digit_chars` | Caractères qui sont des chiffres (`31o2`) |
| `valid/10_space_empty` | L'espace comme caractère vide |
| `valid/11_other_chars` | Caractères inhabituels (`-*@`) |
| `invalid/01` à `16` | Une erreur différente par fichier (voir le nom) |

### Les grosses cartes (performance)

```bash
perl tools/gen_map.pl 1000 1000 1 > /tmp/big
time ./bsq /tmp/big > /dev/null

perl tools/gen_map.pl 10000 10000 1 > /tmp/huge   # ~100 Mo
time ./bsq /tmp/huge > /dev/null
```

La carte de 10 000 × 10 000 doit passer en quelques secondes. Si c'est beaucoup plus lent, vérifie :
la lecture (buffer qui double ?), l'algorithme (programmation dynamique et pas la méthode naïve ?),
l'affichage (pas un `write` par caractère ?).

### Tests à la main

```bash
./bsq < maps/valid/01_subject_example          # entrée standard
cat maps/valid/01_subject_example | ./bsq      # pipe
./bsq maps/valid/02_one_empty_cell nope maps/valid/07_one_line   # 3 résultats séparés par une ligne vide
./bsq maps/                                     # un dossier → map error
```

Garde aussi plusieurs cartes à toi dans `maps/` : le sujet demande de les avoir prêtes pour l'évaluation.

---

## Étape 14 — Vérifier la Norme

```bash
norminette includes/ srcs/
```

Chaque fichier doit afficher `OK!`. Rappels :

- 25 lignes max par fonction, 5 fonctions max par fichier, 4 paramètres max, 5 variables max par fonction.
- Pas de `for`, pas de `do...while`, pas de `switch`, pas de ternaire `? :`.
- Déclarations de variables en début de fonction, une par ligne, sans initialisation sur la même ligne.
- Le header 42 en haut de chaque fichier (dans VS Code : extension « 42 Header », ou `:Stdheader` dans vim à l'école).
- Indentation avec des tabulations.

Une seule erreur de Norme = 0. Lance `norminette` régulièrement, pas seulement à la fin.

---

## Étape 15 — Pousser sur Git

Ne pousse que ce qui est demandé : le `Makefile`, `includes/`, `srcs/` (et tes cartes de test si tu
veux). Le `.gitignore` empêche déjà de pousser les `.o` et le binaire.

```bash
make fclean
git status                  # vérifie qu'il n'y a ni .o ni bsq
git add Makefile includes srcs
git commit -m "bsq: ..."
git push
```

Puis, pour être sûr que ça compile depuis le dépôt :

```bash
cd /tmp && git clone <url-de-ton-depot> verif && cd verif/bsq && make && bash tools/run_tests.sh
```

⚠️ Pour la vraie soumission à 42, le dépôt de rendu est celui fourni par l'intranet (Vogsphere) :
vérifie que les fichiers sont **à la racine attendue** (souvent directement à la racine du dépôt de
rendu, pas dans un sous-dossier `bsq/`).

---

## Étape 16 — Préparer l'évaluation

Pendant la soutenance, on peut te demander d'expliquer n'importe quelle partie. Entraîne-toi à :

- expliquer la formule `1 + min(haut, gauche, diagonale)` avec un exemple dessiné ;
- expliquer pourquoi `>` et pas `>=` donne le carré le plus haut puis le plus à gauche ;
- expliquer ton Makefile et montrer qu'il ne relink pas ;
- montrer que `./bsq < carte` fonctionne ;
- lancer une grosse carte générée et montrer le temps d'exécution ;
- montrer qu'il n'y a pas de fuites mémoire.

Si vous êtes en groupe : **chacun** doit comprendre **tout** le code, pas seulement sa partie.

---

## Checklist finale

- [ ] `make` compile sans warning avec `-Wall -Wextra -Werror`
- [ ] Un deuxième `make` affiche « Nothing to be done »
- [ ] `clean`, `fclean`, `re` fonctionnent
- [ ] `bash tools/run_tests.sh` : 0 KO
- [ ] Une carte 10 000 × 10 000 passe en quelques secondes
- [ ] `valgrind` : aucune fuite, y compris sur les cartes invalides
- [ ] `norminette` : OK partout
- [ ] Seules les fonctions autorisées sont utilisées
- [ ] Le dépôt ne contient ni `.o` ni binaire

---

## Le code de référence

La solution complète est dans ce dossier. Elle suit exactement le découpage de l'étape 2 et
passe les 31 tests de `tools/run_tests.sh` (une carte 10 000 × 10 000 se résout en ~2 secondes).

```bash
make && bash tools/run_tests.sh
```

| Fichier | Étape | Fonctions |
|---|---|---|
| [`Makefile`](Makefile) | 3 | `all`, `clean`, `fclean`, `re` — ne relink pas |
| [`includes/bsq.h`](includes/bsq.h) | 4 | structures `t_map`, `t_square` + tous les prototypes |
| [`srcs/utils.c`](srcs/utils.c) | 5 | `ft_strlen`, `ft_putstr`, `ft_puterr`, `ft_write_all` |
| [`srcs/read_file.c`](srcs/read_file.c) | 6 | `grow` (le « realloc » maison, qui double), `read_all` |
| [`srcs/parse_header.c`](srcs/parse_header.c) | 7 | `is_printable`, `check_chars`, `parse_number`, `parse_header` |
| [`srcs/parse_map.c`](srcs/parse_map.c) | 8 | `line_len`, `parse_map` |
| [`srcs/solve.c`](srcs/solve.c) | 9 | `min3`, `fill_row`, `solve`, `fill_square` |
| [`srcs/print.c`](srcs/print.c) | 10 | `print_map` |
| [`srcs/main.c`](srcs/main.c) | 11 | `process`, `main` |

**Choix faits dans ce code (à savoir expliquer en soutenance) :**

- **`read_all` renvoie aussi la taille lue** (`long *size`). `parse_map` vérifie à la fin que
  `pos == size` : s'il reste quoi que ce soit après la dernière ligne (ligne en trop, octet nul…),
  c'est `map error`.
- **`parse_header` renvoie la position du début de la carte** (longueur de l'en-tête + 1), ou 0 si
  l'en-tête est invalide. `parse_number` calcule le nombre dans un `long` pour détecter le
  dépassement d'`int`, et renvoie 0 si un caractère n'est pas un chiffre (0 = invalide de toute façon).
- **Garde-fou avant le `malloc` de `grid`** : `map->rows > size - pos` → invalide. Chaque ligne fait
  au moins 2 octets, donc une carte qui annonce plus de lignes que d'octets restants est forcément
  fausse ; ça évite un `malloc` géant sur un en-tête comme `2000000000.ox`.
- **Les `'\n'` sont gardés dans le contenu** : `grid[i]` pointe dans le buffer lu (aucune copie), et
  comme les lignes se suivent en mémoire, `print_map` écrit toute la carte en **un seul `write`**
  (`rows × (cols + 1)` octets). `ft_write_all` boucle au cas où `write` n'écrirait qu'une partie.
- **Deux lignes d'entiers seulement** (`dp[0]` = ligne précédente, `dp[1]` = ligne courante), échangées
  à chaque ligne. `fill_row` reçoit le tableau `dp` pour respecter la limite de 4 paramètres.
- **Tout est libéré dans `process`** : `map.grid` est mis à `NULL` au départ, donc `free(map.grid)` est
  sans danger même si l'en-tête était invalide (`free(NULL)` ne fait rien).

⚠️ Le header 42 des fichiers utilise `login` : remplace-le par ton login (extension « 42 Header »
dans VS Code, ou `:Stdheader` dans vim à l'école) avant de rendre le projet.

Bon courage !
