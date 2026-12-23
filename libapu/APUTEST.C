/*
 * APUTEST - check the Am9511A on the board.
 *
 *	C APUTEST.C -LAPUZ -LF		P1 bus, ports 50h/51h
 *	C APUTEST.C -LAPUA -LF		ALTOS RENATUS, ports 18h/19h
 *
 * OLIVEROS 2026. MIT License.
 */
#include <stdio.h>
#include <am9511.h>

int bad;

void chk(name, got, want)
char *name;
double got, want;
{
	double d;

	d = got - want;
	if (d < 0.0)
		d = -d;
	if (d > 0.00001) {
		bad++;
		printf("FAIL %s: %f, expected %f\n", name, got, want);
	} else
		printf("ok   %s\n", name);
}

main()
{
	double a, b;
	unsigned i;

	if (!apuchk()) {
		printf("Am9511A not found\n");
		return 1;
	}
	printf("Am9511A found\n");
	a = 1.25;
	b = 2.5;
	chk("add", a + b, 3.75);
	chk("sub", a - b, -1.25);
	chk("mul", a * b, 3.125);
	chk("div", a / b, 0.5);
	chk("sqrt", sqrt(b), 1.5811388);
	chk("sin", sin(a), 0.9489846);
	chk("cos", cos(a), 0.3153224);
	chk("tan", tan(a), 3.0095697);
	chk("atan", atan(a), 0.8960554);
	chk("log", log(b), 0.9162907);
	chk("exp", exp(a), 3.4903430);
	chk("pow", pow(b, a), 3.1435833);
	for (i = 0; i < 2000; i++)
		a = a + b - b;
	chk("2000 loops", a, 1.25);
	if (bad)
		printf("%d errors\n", bad);
	else
		printf("all tests passed\n");
	return bad != 0;
}
