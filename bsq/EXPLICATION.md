# BSQ — Explication du code, ligne par ligne

> Version courte et directe. Le guide pas à pas est dans [README.md](README.md).

---

## 1. Ce qu'on attend du projet

**Le but :** trouver le **plus grand carré vide** d'une carte et le remplir.

**Entrée :** un fichier carte.

```
9.ox            ← en-tête : 9 lignes, vide = '.', obstacle = 'o', plein = 'x'
...........
....o......
...
```

**Sortie :** la même carte, avec le plus grand carré vide rempli de `x`.

**Règles du sujet :**

| Règle | Détail |
|---|---|
| Nom du programme | `bsq` |
| Fonctions autorisées | `open`, `close`, `read`, `write`, `malloc`, `free`, `exit` (rien d'autre) |
| Compilation | `cc -Wall -Wextra -Werror`, via un Makefile qui **ne relink pas** |
| `./bsq f1 f2` | Traite chaque fichier, avec **une ligne vide entre deux résultats** |
| `./bsq` (sans argument) | Lit **une** carte sur l'entrée standard (`./bsq < carte`) |
| Carte invalide | Affiche `map error\n` sur la sortie standard, puis passe au fichier suivant |
| Égalité de taille | On garde le carré **le plus haut**, puis **le plus à gauche** |

**Une carte est valide si :**
1. L'en-tête contient un nombre > 0, puis 3 caractères imprimables tous différents, puis `\n`.
2. Le nombre de lignes est exactement celui annoncé.
3. Toutes les lignes ont la même longueur (au moins 1 caractère).
4. Chaque ligne finit par `\n`.
5. Elle ne contient que les caractères « vide » et « obstacle ».

---

## 2. Le chemin d'une carte dans le programme

```
main.c          → ouvre le fichier (ou lit l'entrée standard)
  read_file.c   → lit tout le fichier dans une chaîne
  parse_header.c→ lit "9.ox"
  parse_map.c   → vérifie les lignes et les range dans grid
  solve.c       → trouve le plus grand carré, puis le remplit
  print.c       → affiche la carte
utils.c         → petites fonctions d'écriture
```

---

## 3. Le Makefile

```make
NAME	= bsq                         # nom de l'exécutable
CC		= cc                          # compilateur imposé
CFLAGS	= -Wall -Wextra -Werror       # tous les warnings, et chaque warning = erreur
INC		= -I includes                 # où chercher bsq.h

SRCS	= srcs/main.c \               # liste de tous les .c (le \ = la liste continue)
		  srcs/read_file.c \
		  srcs/parse_header.c \
		  srcs/parse_map.c \
		  srcs/solve.c \
		  srcs/print.c \
		  srcs/utils.c

OBJS	= $(SRCS:.c=.o)               # même liste, avec .o à la place de .c

all: $(NAME)                          # `make` tout court = fabriquer bsq

$(NAME): $(OBJS)                      # bsq a besoin de tous les .o
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME)  # assemble les .o en bsq (édition de liens)

%.o: %.c includes/bsq.h               # chaque X.o se fabrique à partir de X.c (et dépend du header)
	$(CC) $(CFLAGS) $(INC) -c $< -o $@  # -c = compile sans lier ; $< = le .c ; $@ = le .o

clean:                                # supprime les .o
	rm -f $(OBJS)

fclean: clean                         # clean, puis supprime aussi bsq
	rm -f $(NAME)

re: fclean all                        # tout effacer puis tout recompiler

.PHONY: all clean fclean re           # ces noms sont des commandes, pas des fichiers
```

**« Ne relink pas »** veut dire qu'un 2ᵉ `make` sans modification affiche `Nothing to be done`. C'est le cas ici : `make` compare les dates des `.o` et de `bsq`, et ne refait que ce qui a changé.

> Les commentaires `#` en fin de ligne sont là pour l'explication. Le vrai Makefile n'en a pas, et les lignes de commande commencent par une **tabulation**.

---

## 4. `includes/bsq.h` : le header

```c
#ifndef BSQ_H                // si BSQ_H n'est pas encore défini…
# define BSQ_H               // …on le définit (empêche d'inclure le fichier deux fois)

# include <unistd.h>         // read, write, close
# include <stdlib.h>         // malloc, free
# include <fcntl.h>          // open, O_RDONLY

typedef struct s_map         // tout ce qu'on sait sur une carte
{
	int		rows;            // nombre de lignes (lu dans l'en-tête)
	int		cols;            // nombre de colonnes
	char	empty;           // caractère vide       ('.')
	char	obstacle;        // caractère obstacle   ('o')
	char	full;            // caractère plein      ('x')
	char	**grid;          // grid[i] = début de la ligne i
}	t_map;

typedef struct s_square      // le meilleur carré trouvé
{
	int	size;                // taille du côté
	int	row;                 // ligne du coin BAS-DROITE
	int	col;                 // colonne du coin BAS-DROITE
}	t_square;

// prototypes : la liste des fonctions partagées entre les fichiers
int		ft_strlen(char *str);
void	ft_putstr(char *str);
void	ft_puterr(void);
void	ft_write_all(char *str, long len);
char	*read_all(int fd, long *size);
long	parse_header(char *content, t_map *map);
int		parse_map(char *content, long size, t_map *map);
int		solve(t_map *map, t_square *best);
void	fill_square(t_map *map, t_square *best);
void	print_map(t_map *map);

#endif
```

---

## 5. `srcs/utils.c` : écrire à l'écran

```c
int	ft_strlen(char *str)             // longueur d'une chaîne
{
	int	len;

	len = 0;
	while (str[len])                 // avance jusqu'au '\0' final
		len++;
	return (len);
}

void	ft_putstr(char *str)         // affiche une chaîne
{
	write(1, str, ft_strlen(str));   // 1 = sortie standard
}

void	ft_puterr(void)              // affiche le message d'erreur du sujet
{
	ft_putstr("map error\n");        // sur la sortie STANDARD (le sujet le demande)
}

void	ft_write_all(char *str, long len)  // écrit len octets, même si write en écrit moins
{
	long	ret;

	while (len > 0)                  // tant qu'il reste des octets à écrire
	{
		ret = write(1, str, len);    // ret = nombre d'octets vraiment écrits
		if (ret <= 0)                // erreur → on abandonne
			return ;
		str += ret;                  // on avance après ce qui est écrit
		len -= ret;                  // il en reste moins
	}
}
```

---

## 6. `srcs/read_file.c` : lire tout le fichier

On ne connaît pas la taille du fichier, et `realloc` est interdit. Donc : buffer de 4096 octets, qu'on **double** quand il est plein.

```c
static char	*grow(char *buf, long len, long *cap)  // notre "realloc" : buffer 2× plus grand
{
	char	*new_buf;
	long	i;

	new_buf = malloc(*cap * 2 + 1);  // nouvelle zone, 2× plus grande (+1 pour le '\0')
	if (new_buf)                     // si le malloc a marché…
	{
		i = 0;
		while (i < len)              // …on recopie les len octets déjà lus
		{
			new_buf[i] = buf[i];
			i++;
		}
	}
	free(buf);                       // l'ancien buffer ne sert plus
	*cap = *cap * 2;                 // la capacité a doublé
	return (new_buf);                // NULL si le malloc a raté
}

char	*read_all(int fd, long *size)  // renvoie tout le fichier ; *size = nombre d'octets lus
{
	char	*buf;
	long	cap;
	long	ret;

	cap = 4096;                      // capacité de départ
	*size = 0;                       // rien lu pour l'instant
	ret = 1;                         // valeur > 0 pour entrer dans la boucle
	buf = malloc(cap + 1);
	while (buf && ret > 0)           // tant qu'il y a un buffer et que read lit quelque chose
	{
		if (*size == cap)            // buffer plein → on l'agrandit
			buf = grow(buf, *size, &cap);
		if (buf)                     // lit dans la place libre, à la suite de ce qui est déjà lu
			ret = read(fd, buf + *size, cap - *size);
		if (buf && ret > 0)
			*size += ret;            // on compte les octets lus
	}                                // on sort quand ret == 0 (fin) ou ret < 0 (erreur)
	if (buf && ret < 0)              // erreur de lecture (ex. un dossier)
	{
		free(buf);
		buf = NULL;
	}
	if (buf)
		buf[*size] = '\0';           // on termine la chaîne
	return (buf);                    // NULL = erreur → "map error"
}
```

---

## 7. `srcs/parse_header.c` : lire la 1ʳᵉ ligne (`9.ox`)

Les **3 derniers** caractères sont vide / obstacle / plein. **Tout ce qui est devant** est le nombre de lignes.

```c
static int	is_printable(char c)     // vrai si c est un caractère imprimable
{
	return (c >= 32 && c <= 126);    // table ASCII : de l'espace jusqu'à '~'
}

static int	check_chars(t_map *map)  // les 3 caractères sont-ils valides ?
{
	if (!is_printable(map->empty) || !is_printable(map->obstacle)
		|| !is_printable(map->full))
		return (0);                  // un des trois n'est pas imprimable
	if (map->empty == map->obstacle || map->empty == map->full
		|| map->obstacle == map->full)
		return (0);                  // deux caractères identiques
	return (1);
}

static long	parse_number(char *str, long len)  // "9" → 9 ; renvoie 0 si invalide
{
	long	i;
	long	n;

	n = 0;
	i = 0;
	while (i < len)
	{
		if (str[i] < '0' || str[i] > '9')
			return (0);              // pas un chiffre (ex. '-', '+', ' ')
		n = n * 10 + (str[i] - '0'); // ajoute le chiffre : "12" → 1, puis 12
		if (n > 2147483647)
			return (0);              // dépasse un int → invalide
		i++;
	}
	return (n);
}

long	parse_header(char *content, t_map *map)  // renvoie où commence la carte, 0 si erreur
{
	long	len;
	long	n;

	len = 0;
	while (content[len] && content[len] != '\n')
		len++;                       // len = longueur de la 1ʳᵉ ligne
	if (content[len] != '\n' || len < 4)
		return (0);                  // pas de '\n', ou trop court (il faut 1 chiffre + 3 caractères)
	map->empty = content[len - 3];   // 3ᵉ caractère avant la fin
	map->obstacle = content[len - 2];
	map->full = content[len - 1];    // dernier caractère
	if (!check_chars(map))
		return (0);
	n = parse_number(content, len - 3);  // le nombre = tout sauf les 3 derniers
	if (n == 0)
		return (0);                  // 0 ligne, ou nombre invalide
	map->rows = (int)n;
	return (len + 1);                // la carte commence juste après le '\n'
}
```

---

## 8. `srcs/parse_map.c` : vérifier les lignes

On ne copie pas les lignes : `grid[i]` **pointe directement** dans le texte lu.

```c
static int	line_len(char *line, t_map *map)  // longueur d'une ligne, -1 si caractère interdit
{
	int	len;

	len = 0;
	while (line[len] != '\n')        // jusqu'à la fin de la ligne
	{
		if (line[len] != map->empty && line[len] != map->obstacle)
			return (-1);             // ni vide ni obstacle (ou '\0' = fin du fichier sans '\n')
		len++;
	}
	return (len);
}

int	parse_map(char *content, long size, t_map *map)  // 1 = carte valide, 0 = invalide
{
	long	pos;
	int		i;
	int		len;

	pos = parse_header(content, map);    // pos = début de la 1ʳᵉ ligne de la carte
	if (pos == 0 || map->rows > size - pos)
		return (0);                  // en-tête faux, ou plus de lignes annoncées que d'octets restants
	map->grid = malloc(sizeof(char *) * map->rows);  // un pointeur par ligne
	if (!map->grid)
		return (0);
	i = 0;
	while (i < map->rows)            // pour chaque ligne annoncée
	{
		len = line_len(content + pos, map);
		if (len <= 0 || (i > 0 && len != map->cols))
			return (0);              // ligne vide, caractère interdit, ou longueur différente
		map->cols = len;             // la 1ʳᵉ ligne fixe la largeur
		map->grid[i] = content + pos;    // grid[i] pointe sur le début de la ligne
		pos += len + 1;              // saute la ligne et son '\n'
		i++;
	}
	return (pos == size);            // il ne doit rien rester après (sinon : lignes en trop)
}
```

---

## 9. `srcs/solve.c` : trouver le plus grand carré

**L'idée :** pour chaque case, on calcule la **taille du plus grand carré vide dont elle est le coin bas-droite**.

| La case est… | Valeur |
|---|---|
| un obstacle | `0` (aucun carré possible) |
| vide, sur la 1ʳᵉ ligne ou la 1ʳᵉ colonne | `1` (la case seule) |
| vide, à l'intérieur | `1 + min(haut, gauche, diagonale)` |

```
diagonale  haut          Le voisin le plus petit limite le carré.
gauche     X             Le « 1 + » ajoute la case X (une ligne et une colonne de plus).
```

**Exemple :**

```
Carte        Valeurs       Résultat
. . . o      1 1 1 0       x x x o
. . . .      1 2 2 1       x x x .
. . . .      1 2 3 2       x x x .
o . . .      0 1 2 3       o . . .
```

Le max est 3, trouvé en premier en (2,2). Le carré va donc de (0,0) à (2,2).

**Mémoire :** on ne garde que **2 lignes** de nombres, `prev` (la ligne d'avant) et `cur` (la ligne courante).

```c
static int	min3(int a, int b, int c)    // le plus petit de 3 nombres
{
	if (b < a)
		a = b;                       // a = min(a, b)
	if (c < a)
		a = c;                       // a = min(a, c)
	return (a);
}

static void	fill_row(t_map *map, int i, int **dp, t_square *best)  // calcule la ligne i
{
	int	j;
	int	*prev;
	int	*cur;

	prev = dp[0];                    // valeurs de la ligne i-1
	cur = dp[1];                     // valeurs de la ligne i (à remplir)
	j = 0;
	while (j < map->cols)            // de gauche à droite (cur[j-1] doit être prêt)
	{
		if (map->grid[i][j] == map->obstacle)
			cur[j] = 0;              // obstacle
		else if (i == 0 || j == 0)
			cur[j] = 1;              // bord haut ou gauche
		else                         // haut, gauche, diagonale
			cur[j] = 1 + min3(prev[j], cur[j - 1], prev[j - 1]);
		if (cur[j] > best->size)     // nouveau record ? (> et pas >= : on garde le 1er trouvé)
		{
			best->size = cur[j];
			best->row = i;           // coin bas-droite
			best->col = j;
		}
		j++;
	}
}

int	solve(t_map *map, t_square *best)  // 1 = ok, 0 = malloc raté
{
	int	*dp[2];
	int	*tmp;
	int	i;
	int	ok;

	best->size = 0;                  // pas encore de carré
	best->row = 0;
	best->col = 0;
	dp[0] = malloc(sizeof(int) * map->cols);   // ligne prev
	dp[1] = malloc(sizeof(int) * map->cols);   // ligne cur
	ok = (dp[0] != NULL && dp[1] != NULL);
	i = 0;
	while (ok && i < map->rows)      // pour chaque ligne
	{
		fill_row(map, i, dp, best);
		tmp = dp[0];                 // échange : cur devient prev,
		dp[0] = dp[1];               // l'ancien prev sera réécrit
		dp[1] = tmp;
		i++;
	}
	free(dp[0]);                     // free(NULL) ne fait rien : sans danger
	free(dp[1]);
	return (ok);
}

void	fill_square(t_map *map, t_square *best)  // dessine le carré
{
	int	i;
	int	j;

	i = best->row - best->size + 1;  // ligne du haut du carré
	while (i <= best->row)
	{
		j = best->col - best->size + 1;  // colonne de gauche du carré
		while (j <= best->col)
		{
			map->grid[i][j] = map->full; // case remplie
			j++;
		}
		i++;
	}                                // si size == 0 : la boucle ne tourne pas
}
```

---

## 10. `srcs/print.c` : afficher

```c
void	print_map(t_map *map)
{
	long	total;

	total = (long)map->rows * ((long)map->cols + 1);  // lignes × (colonnes + '\n')
	ft_write_all(map->grid[0], total);   // toute la carte en un seul write
}
```

Ça marche parce que les lignes se suivent dans le texte lu, avec leurs `\n`. Un seul `write` est très rapide, alors qu'un `write` par caractère serait beaucoup trop lent sur une grosse carte.

---

## 11. `srcs/main.c` : le point d'entrée

```c
static void	process(int fd)          // traite UNE carte lue depuis fd
{
	t_map		map;
	t_square	best;
	char		*content;
	long		size;

	map.grid = NULL;                 // pour que free(map.grid) soit sûr même en cas d'erreur
	content = read_all(fd, &size);
	if (!content || !parse_map(content, size, &map) || !solve(&map, &best))
		ft_puterr();                 // lecture, carte ou malloc raté → "map error"
	else
	{
		fill_square(&map, &best);
		print_map(&map);
	}
	free(map.grid);                  // on libère tout, dans tous les cas
	free(content);
}

int	main(int argc, char **argv)
{
	int	i;
	int	fd;

	if (argc == 1)                   // aucun argument → entrée standard
		process(0);                  // 0 = fd de l'entrée standard
	i = 1;
	while (i < argc)                 // pour chaque fichier
	{
		if (i > 1)
			write(1, "\n", 1);       // ligne vide ENTRE deux résultats
		fd = open(argv[i], O_RDONLY);
		if (fd < 0)
			ft_puterr();             // fichier introuvable → "map error", on continue
		else
		{
			process(fd);
			close(fd);
		}
		i++;
	}
	return (0);
}
```

---

## 12. Tester

```bash
make                       # compile
make                       # doit afficher "Nothing to be done"
bash tools/run_tests.sh    # 31 tests : doit finir par "0 KO"
./bsq < maps/valid/01_subject_example   # entrée standard
norminette includes/ srcs/              # Norme
```
