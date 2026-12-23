#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <stat.h>
int bad, n;
void ck(s, c) char *s; int c; { n++; if (!c) { bad++; printf("FAIL %s\n", s); } }
main()
{
	struct stat st; char *p; FILE *f; char *e; struct tm t; long v; char b[40]; div_t q;
	static int yy[] = { 70, 99, 100, 104, 126, 137 };
	int i, m; long r;

	f = fopen("ENVIRON", "w"); fprintf(f, "PATH=A:\nLAST=xyz"); fclose(f);
	p = getenv("LAST"); ck("getenv last line", p && strcmp(p, "xyz") == 0);
	p = getenv("PATH"); ck("getenv", p && strcmp(p, "A:") == 0);
	ck("getenv missing", getenv("NOPE") == 0);
	remove("ENVIRON");
	ck("stat missing", stat("NOFILE.XXX", &st) == -1);
	ck("stat", stat("UNI.C", &st) == 0 && st.st_size > 100L);
	v = strtol(" -0x1F rest", &e, 0); ck("strtol", v == -31L && strcmp(e, " rest") == 0);
	ck("strtoul", strtoul("4294967295", &e, 10) == 0xFFFFFFFF);
	q = div(17, 5); ck("div", q.quot == 3 && q.rem == 2);
	strcpy(b, "abcdef"); memmove(b + 2, b, 4); ck("memmove", strcmp(b, "ababcd") == 0);
	ck("strspn", strspn("aab1", "ab") == 3 && strcspn("xy,z", ",") == 2);
	ck("strpbrk", strcmp(strpbrk("a=b", "="), "=b") == 0);
	ck("memchr", memchr("abc", 'c', 3) != 0 && memchr("abc", 'z', 3) == 0);
	for (i = 0; i < 6; i++)
		for (m = -1; m < 14; m += 3) {
			memset(&t, 0, sizeof t);
			t.tm_year = yy[i]; t.tm_mon = m; t.tm_mday = 31; t.tm_hour = 25; t.tm_min = -5; t.tm_sec = 61;
			r = mktime(&t);
			printf("MK %d %d %ld %d %d %d %d %d\n", yy[i], m, r, t.tm_year, t.tm_mon, t.tm_mday, t.tm_wday, t.tm_yday);
		}
	printf("%d checks, %d failed\n", n, bad);
	return 0;
}
