#include <stdio.h>
#include <math.h>
void o(s, i, x) char *s; int i; double x; { printf("%s %d %08lx\n", s, i, *(long *)&x); }
main()
{
	int i; double x, h;
	h = 16;
	for (i = 1; i <= 60; i++) {
		x = i; x = x / h;
		o("sin", i, sin(x)); o("cos", i, cos(x)); o("tan", i, tan(x)); o("atan", i, atan(x));
		o("exp", i, exp(x)); o("log", i, log(x)); o("sqrt", i, sqrt(x)); o("pow", i, pow(x, x)); o("log10", i, log10(x));
		if (i <= 15) { o("asin", i, asin(x)); o("acos", i, acos(x)); }
	}
	return 0;
}
