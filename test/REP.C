#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <time.h>
int bad, n;
void ck(s, c) char *s; int c; { n++; if (!c) { bad++; printf("FAIL %s\n", s); } }
int cmp(a, b) void *a, *b; { return *(int *)a - *(int *)b; }
char b[80], c[80];
main()
{
	int i, k; long l; FILE *f; static int v[] = { 5, -3, 9, 0, 7, 7, -8, 1 };
	struct tm *tp; time_t t0;
	ck("memcpy ret", (char *)memcpy(b, "abc", 4) == b);
	ck("memcmp unsigned", memcmp("\200", "\1", 1) > 0);
	ck("free(NULL)", (free((char *)0), 1));
	ck("calloc overflow", calloc(300, 300) == 0);
	ck("malloc wrap", malloc(65535) == 0);
	ck("isprint tab", !isprint('\t'));
	ck("isprint ~", isprint('~') != 0);
	ck("atoi ws", atoi("\n\t 42") == 42);
	ck("atol", atol(" -70000") == -70000L);
	ck("labs", labs(-70000L) == 70000L);
	l = LONG_MIN; ck("LONG_MIN", l < 0L);
	strcpy(b, "a,b");
	ck("index end", strchr(b, 0) == b + 3);
	sprintf(b, "%i", 12); ck("printf %i", strcmp(b, "12") == 0);
	sprintf(b, "%-5d|", 12); ck("printf %-5d", strcmp(b, "12   |") == 0);
	sprintf(b, "%*d|", -5, 12); ck("printf neg star", strcmp(b, "12   |") == 0);
	i = sprintf(b, "%ld", -123456L); ck("sprintf ret", i == 7);
	i = printf("abc\n"); ck("printf ret", i == 4);
	i = 0; sscanf("+17", "%d", &i); ck("scanf +17", i == 17);
	i = 0; sscanf("0x1F", "%i", &i); ck("scanf %i hex", i == 31);
	qsort(v, 8, sizeof(int), cmp);
	for (k = 1, i = 1; i < 8; i++) if (v[i-1] > v[i]) k = 0;
	ck("qsort", k);
	f = fopen("T.TMP", "w"); ck("fopen w", f != 0);
	fprintf(f, "uno\ndos\ntres\n"); fclose(f);
	f = fopen("T.TMP", "r");
	b[0] = 'x'; ck("fgets 1", fgets(b, 1, f) != 0 && b[0] == 0);
	fgets(b, 80, f); ck("fgets", strcmp(b, "uno\n") == 0);
	fseek(f, 0L, 0); ungetc('Z', f); ck("ungetc tras fseek", fgetc(f) == 'Z');
	fclose(f); 
	f = fopen("T.TMP", "a"); fprintf(f, "cua\n"); fclose(f);
	f = fopen("T.TMP", "r"); for (i = 0; fgets(b, 80, f); i++) strcpy(c, b);
	ck("append", i == 4 && strcmp(c, "cua\n") == 0); fclose(f);
	ck("remove", remove("T.TMP") == 0);
	ck("fopen no existe", fopen("NOHAY.XXX", "r") == 0);
	t0 = 0; tp = gmtime(&t0); ck("gmtime 1970", tp->tm_year == 70 && tp->tm_mday == 1);
	printf("%d pruebas, %d fallas\n", n, bad);
	return 0;
}
