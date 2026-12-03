#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char	**ft_split(char *str, char *charset);

static void	check(char *str, char *charset, char **expected)
{
	char	**tab;
	int		i;
	int		ok;

	tab = ft_split(str, charset);
	ok = (tab != NULL);
	i = 0;
	while (ok && expected[i])
	{
		ok = tab[i] && strcmp(tab[i], expected[i]) == 0;
		i++;
	}
	ok = ok && tab[i] == NULL;
	printf("%s  ft_split(\"%s\", \"%s\") ->", ok ? "OK" : "KO", str, charset);
	i = 0;
	while (tab && tab[i])
	{
		printf(" [%s]", tab[i]);
		free(tab[i++]);
	}
	printf(" [NULL]\n");
	free(tab);
}

int	main(void)
{
	char	*e1[] = {"Hello", "42", "Paris", NULL};
	char	*e2[] = {"a", "b", "c", NULL};
	char	*e3[] = {NULL};
	char	*e4[] = {"mot", NULL};

	check("  Hello 42  Paris ", " ", e1);
	check("a,b;;c", ",;", e2);
	check(",,;;", ",;", e3);
	check("", " ", e3);
	check("mot", "", e4);
	return (0);
}
