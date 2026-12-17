#include <stdio.h>

int readNumber(int min, int max);

void weekend(int day, int aCount, int *health, int *energy,
    int *knowledge, int *social)
{
    int choice;
    int ok;
    int dh = 0;
    int de = 0;
    int dk = 0;
    int ds = 0;

    printf("\n========== CHU NHAT - CUOI TUAN (tuan %d) ==========\n", day / 7);
    printf("Chuyen can tuan nay: %d/5 buoi.\n", aCount);

    if (aCount >= 5) {
        dk = dk + 4;
        ds = ds + 2;
        printf("Chuyen can tuyet doi: K+4 S+2.\n");
    } else if (aCount >= 3) {
        dk = dk + 2;
        printf("Chuyen can kha: K+2.\n");
    } else {
        printf("Nghi hoc nhieu, khong co thuong chuyen can.\n");
    }

    printf("\nChon hoat dong cho Chu nhat (E=%d):\n", *energy);
    printf("1. Ngu nuong        H+3 E+25\n");
    printf("2. On bai           E-10 K+8\n");
    printf("3. Gap ban be       H+1 E-8 S+12\n");
    printf("4. Chay bo          H+6 E-12 S+3\n");

    do {
        printf("Chon 1..4: ");
        choice = readNumber(1, 4);
        ok = 1;
        switch (choice) {
            case 2:
                if (*energy <= 10) {
                    ok = 0;
                }
                break;
            case 3:
                if (*energy <= 8) {
                    ok = 0;
                }
                break;
            case 4:
                if (*energy <= 12) {
                    ok = 0;
                }
                break;
            default:
                break;
        }
        if (!ok) {
            printf("Khong du nang luong. Chon lai.\n");
        }
    } while (!ok);

    switch (choice) {
        case 1:
            printf("Ban chon: Ngu nuong\n");
            dh = dh + 3;
            de = de + 25;
            break;
        case 2:
            printf("Ban chon: On bai\n");
            de = de - 10;
            dk = dk + 8;
            break;
        case 3:
            printf("Ban chon: Gap ban be\n");
            dh = dh + 1;
            de = de - 8;
            ds = ds + 12;
            break;
        default:
            printf("Ban chon: Chay bo\n");
            dh = dh + 6;
            de = de - 12;
            ds = ds + 3;
            break;
    }

    *health = *health + dh;
    if (*health > 100) {
        *health = 100;
    }
    *energy = *energy + de;
    if (*energy > 100) {
        *energy = 100;
    }
    *knowledge = *knowledge + dk;
    if (*knowledge > 100) {
        *knowledge = 100;
    }
    *social = *social + ds;
    if (*social > 100) {
        *social = 100;
    }

    printf("Thay doi: H%+d E%+d K%+d S%+d\n", dh, de, dk, ds);
    printf("Sau cuoi tuan: H=%d E=%d K=%d S=%d\n",
        *health, *energy, *knowledge, *social);
}
