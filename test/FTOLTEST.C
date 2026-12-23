/* Float to integer conversion must truncate towards zero. */
#include <stdio.h>
#include <math.h>

int bad;

void ck(x, want)
double x;
long want;
{
	long got;

	got = (long)x;
	if (got != want) {
		bad++;
		printf("(long)%f = %ld, expected %ld\n", x, got, want);
	}
}

main()
{
	double x;
	unsigned long u;
	unsigned int w;

	ck(0.0, 0L);
	ck(0.5, 0L);
	ck(0.999, 0L);
	ck(1.0, 1L);
	ck(1.5, 1L);
	ck(2.75, 2L);
	ck(-0.75, 0L);
	ck(-1.5, -1L);
	ck(-2.75, -2L);
	ck(100.75, 100L);
	ck(65535.5, 65535L);
	x = 8388607L;
	ck(x + 0.5, 8388607L);
	ck(-16777216.0, -16777216L);
	x = 3000000000.0;
	u = (unsigned long)x;
	if (u != 3000000000) {
		bad++;
		printf("unsigned long: %lu\n", u);
	}
	x = 40000.75;
	w = (unsigned int)x;
	if (w != 40000) {
		bad++;
		printf("unsigned int: %u\n", w);
	}
	if (floor(2.75) != 2.0 || floor(-2.25) != -3.0 || floor(-3.0) != -3.0) {
		bad++;
		printf("floor\n");
	}
	if (ceil(2.25) != 3.0 || ceil(-2.75) != -2.0 || ceil(3.0) != 3.0) {
		bad++;
		printf("ceil\n");
	}
	printf("%d errors\n", bad);
	return 0;
}
