#include <stdio.h>
#include "ft.h"

int	main(void)
{
	int	a;
	int	b;

	a = 1;
	b = 2;
	ft_swap(&a, &b);
	ft_putchar('[');
	ft_putstr("libft");
	ft_putchar(']');
	ft_putchar('\n');
	fflush(stdout);
	printf("%s  ft_swap         -> a=%d b=%d\n", (a == 2 && b == 1) ? "OK" : "KO", a, b);
	printf("%s  ft_strlen       -> %d\n", ft_strlen("Hello") == 5 ? "OK" : "KO",
		ft_strlen("Hello"));
	printf("%s  ft_strcmp egal  -> %d\n", ft_strcmp("abc", "abc") == 0 ? "OK" : "KO",
		ft_strcmp("abc", "abc"));
	printf("%s  ft_strcmp <     -> %d\n", ft_strcmp("abc", "abd") < 0 ? "OK" : "KO",
		ft_strcmp("abc", "abd"));
	printf("%s  ft_strcmp >     -> %d\n", ft_strcmp("abcd", "abc") > 0 ? "OK" : "KO",
		ft_strcmp("abcd", "abc"));
	return (0);
}
