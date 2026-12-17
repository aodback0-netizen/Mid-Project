/* resolve.c - xu ly lua chon cua su kien: resolveOptions, resolve2, resolve3.
   Duoc main.c #include truoc events.c. Thu tu cot cua d: M H E K S P. */
#include <stdio.h>
#include "functCall.h"

/* Ham tong quat cho phep n lua chon (n = 2 cho events.c, n = 3 cho events-2.c).
   Thu tu cot cua d: M H E K S P.
   Tra ve choice (1..n). */
int resolveOptions(int n, Player *p, const char * const text[], const int d[][6])
{
    const char *label = "MHEKSP";
    int i, j, choice;

    for (i = 0; i < n; i++) {
        printf("%d. %s (", i + 1, text[i]);
        for (j = 0; j < 6; j++) {
            if (d[i][j] != 0) {
                printf(" %c%+d", label[j], d[i][j]);
            }
        }
        printf(" )\n");
    }

    printf("Chon 1..%d: ", n);
    choice = readNumber(1, n);
    while (d[choice - 1][0] < 0 && !pay(p, -d[choice - 1][0])) {
        printf("Khong du tien. Chon lai: ");
        choice = readNumber(1, n);
    }

    i = choice - 1;
    if (d[i][0] > 0) {
        earn(p, d[i][0]);   /* tien thuong cung di qua earn() nen earned luon dung */
    }
    p->health = clamp(p->health + d[i][1]);
    p->energy = clamp(p->energy + d[i][2]);
    p->knowledge = clamp(p->knowledge + d[i][3]);
    p->social = clamp(p->social + d[i][4]);
    p->progress = clamp(p->progress + d[i][5]);

    return choice;
}

/* Giu nguyen hanh vi goc cho events-2.c: tra ve 1 neu chon 1, 2 neu chon 2 hoac 3 */
int resolve3(Player *p, const char *t1, const char *t2, const char *t3,
    const int d[3][6])
{
    const char *text[3];
    int choice;

    text[0] = t1; text[1] = t2; text[2] = t3;
    choice = resolveOptions(3, p, text, d);
    return choice == 1 ? 1 : 2;
}

/* Su kien 2 lua chon (dung trong eventBasic). */
int resolve2(Player *p, const char *t1, const char *t2, const int d[2][6])
{
    const char *text[2];

    text[0] = t1; text[1] = t2;
    return resolveOptions(2, p, text, d);
}
