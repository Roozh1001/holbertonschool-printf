#include <stdio.h>
#include "../main.h"

int main(void)
{
	int len, len2;

	len = _printf("Hello %s, char: %c, percent: %%\n", "world", 'A');
	len2 = printf("Hello %s, char: %c, percent: %%\n", "world", 'A');
	printf("%d %d\n", len, len2);
	_printf("%s\n", NULL);
	printf("%s\n", NULL);
	_printf("%");
	_printf("%c%s%c|%s%%\n", 'x', "mid", 'y', "end");
	printf("%c%s%c|%s%%\n", 'x', "mid", 'y', "end");
	len = _printf("Num: %d %i\n", 123, -45);
	len2 = printf("Num: %d %i\n", 123, -45);
	printf("%d %d\n", len, len2);
	_printf("%d\n", 0);
	_printf("%d\n", 2147483647);
	_printf("%d\n", -2147483647 - 1);

	return (0);
}
