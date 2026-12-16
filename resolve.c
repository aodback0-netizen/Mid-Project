/* resolve.c - xu ly lua chon cua su kien: resolveOptions, resolve2, resolve3.
   Duoc main.c #include truoc events.c. Thu tu cot cua d: M H E K S P. */
#include <stdio.h>
#include "functCall.h"

/* Ham tong quat cho phep n lua chon (n = 2 cho events.c, n = 3 cho events-2.c).
   Thu tu cot cua d: M H E K S P.
   Tra ve choice (1..n). */
int resolveOptions(int n, int *money, int *health, int *energy,
    int *knowledge, int *social, int *progress, int *spent,
    const char * const text[], const int d[][6])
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
    while (d[choice - 1][0] < 0 && !pay(money, spent, -d[choice - 1][0])) {
        printf("Khong du tien. Chon lai: ");
        choice = readNumber(1, n);
    }

    i = choice - 1;
    if (d[i][0] > 0) {
        *money += d[i][0];
    }
    *health = clamp(*health + d[i][1]);
    *energy = clamp(*energy + d[i][2]);
    *knowledge = clamp(*knowledge + d[i][3]);
    *social = clamp(*social + d[i][4]);
    *progress = clamp(*progress + d[i][5]);

    return choice;
}

/* Giu nguyen hanh vi goc cho events-2.c: tra ve 1 neu chon 1, 2 neu chon 2 hoac 3 */
int resolve3(int *money, int *health, int *energy, int *knowledge,
    int *social, int *progress, int *spent,
    const char *t1, const char *t2, const char *t3, const int d[3][6])
{
    const char *text[3] = { t1, t2, t3 };
    int choice = resolveOptions(3, money, health, energy, knowledge,
        social, progress, spent, text, d);
    return choice == 1 ? 1 : 2;
}

/* Su kien 2 lua chon (dung trong eventBasic). */
int resolve2(int *money, int *health, int *energy, int *knowledge,
    int *social, int *progress, int *spent,
    const char *t1, const char *t2, const int d[2][6])
{
    const char *text[2] = { t1, t2 };
    return resolveOptions(2, money, health, energy, knowledge,
        social, progress, spent, text, d);
}
