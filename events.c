#include <stdio.h>
#include <stdlib.h>
#include "functCall.h"
#include "events.h"

int resolve2(int *money, int *health, int *energy, int *knowledge,
    int *social, int *progress, int *spent,
    const char *t1, const char *t2, const int d[2][6])
{
    const char *text[2] = { t1, t2 };
    return resolveOptions(2, money, health, energy, knowledge,
        social, progress, spent, text, d);
}

int eventBasic(int day, int roll, int *money, int *health, int *energy,
    int *knowledge, int *social, int *progress, int *spent)
{
    int eventType = rand() % 100;
    int eventID;

    (void)roll;

    if (eventType < 20) {
        eventID = rand() % 6 + 1;
        printf("\n========== EVENT BIG ==========\n");

        switch (eventID) {
        case 1: {
            const int d[2][6] = { {-150, 0, 0, 0, 0, 5}, {0, 0, 0, 0, 5, 2} };
            printf("\n[Ngay %d] LAPTOP CUA BAN BAT NGO BI HONG!\n", day);
            return resolve2(money, health, energy, knowledge, social, progress, spent,
                "Mang di sua", "Nho ban giup", d);
        }
        case 2: {
            const int d[2][6] = { {0, 0, -12, 0, 0, 20}, {0, 0, 0, 0, 5, 12} };
            printf("\n[Ngay %d] HAN NOP ASSIGNMENT DANG DEN GAN!\n", day);
            return resolve2(money, health, energy, knowledge, social, progress, spent,
                "Thuc hien ngay", "Lam cung nhom", d);
        }
        case 3: {
            const int d[2][6] = { {-100, 15, 0, 0, 0, 0}, {0, 5, 8, 0, 0, -5} };
            printf("\n[Ngay %d] BAN CAM THAY KHONG KHOE!\n", day);
            return resolve2(money, health, energy, knowledge, social, progress, spent,
                "Di kham", "Nghi ngoi", d);
        }
        case 4: {
            const int d[2][6] = { {200, 0, -15, 0, 0, 0}, {0, 0, 3, 5, 0, 0} };
            printf("\n[Ngay %d] Ban nhan duoc mot cong viec tot!\n", day);
            return resolve2(money, health, energy, knowledge, social, progress, spent,
                "Nhan viec", "Tu choi", d);
        }
        case 5: {
            const int d[2][6] = { {0, 0, -10, 10, 0, 0}, {0, 0, 0, 6, 5, 0} };
            printf("\n[Ngay %d] Ban co co hoi nhan hoc bong!\n", day);
            return resolve2(money, health, energy, knowledge, social, progress, spent,
                "Tap trung on tap", "Nho ban hoc cung", d);
        }
        default: {
            const int d[2][6] = { {0, 0, -8, 0, 10, 0}, {0, 0, 0, 6, 0, 5} };
            printf("\n[Ngay %d] Lop ban to chuc mot su kien lon!\n", day);
            return resolve2(money, health, energy, knowledge, social, progress, spent,
                "Tham gia", "O lai hoc", d);
        }
        }
    } else {
        eventID = rand() % 15 + 1;
        printf("\n========== NORMAL EVENT ==========\n");

        switch (eventID) {
        case 1: {
            const int d[2][6] = { {-100, 5, 0, 0, 0, 0}, {0, 0, 5, 0, 0, 0} };
            printf("Ban tim duoc mot bua an gia re.\n");
            return resolve2(money, health, energy, knowledge, social, progress, spent,
                "Mua bua an", "Tu nau an", d);
        }
        case 2: {
            const int d[2][6] = { {0, 0, 0, 8, 0, 0}, {0, 5, 0, 0, 0, 0} };
            printf("Ban co thoi gian den thu vien.\n");
            return resolve2(money, health, energy, knowledge, social, progress, spent,
                "Doc sach", "Nghi ngoi", d);
        }
        case 3: {
            const int d[2][6] = { {0, 0, -5, 0, 8, 0}, {0, 0, 5, 0, 0, 0} };
            printf("Ban cung phong can ban giup do.\n");
            return resolve2(money, health, energy, knowledge, social, progress, spent,
                "Giup ban", "Tu choi", d);
        }
        case 4: {
            const int d[2][6] = { {200, 0, -8, 0, 0, 0}, {0, 5, 0, 0, 0, 0} };
            printf("Ban co co hoi lam them.\n");
            return resolve2(money, health, energy, knowledge, social, progress, spent,
                "Lam them", "Tu choi", d);
        }
        case 5: {
            const int d[2][6] = { {0, 0, -5, 5, 0, 0}, {-100, 0, 0, 5, 0, 0} };
            printf("Ban lam that lac tai lieu hoc tap.\n");
            return resolve2(money, health, energy, knowledge, social, progress, spent,
                "Tim lai", "Mua tai lieu moi", d);
        }
        case 6: {
            const int d[2][6] = { {0, 0, -5, 0, 8, 0}, {0, 0, 0, 5, 0, 0} };
            printf("Ban be ru ban tham gia tro choi nho.\n");
            return resolve2(money, health, energy, knowledge, social, progress, spent,
                "Tham gia", "Tu choi", d);
        }
        case 7: {
            const int d[2][6] = { {-100, 0, 5, 0, 0, 0}, {0, 3, -8, 0, 0, 0} };
            printf("Xe cua ban gap truc trac.\n");
            return resolve2(money, health, energy, knowledge, social, progress, spent,
                "Sua xe", "Di bo", d);
        }
        case 8: {
            const int d[2][6] = { {0, 0, -5, 8, 0, 0}, {0, 0, 0, 0, 3, 0} };
            printf("Ban bat ngo co mot bai kiem tra nho.\n");
            return resolve2(money, health, energy, knowledge, social, progress, spent,
                "On tap", "Bo qua", d);
        }
        case 9: {
            const int d[2][6] = { {0, 0, -8, 3, 0, 0}, {0, 5, 0, 0, 0, 0} };
            printf("Ban ngu quen va suyt tre hoc.\n");
            return resolve2(money, health, energy, knowledge, social, progress, spent,
                "Chay den lop", "Nghi ngoi", d);
        }
        case 10: {
            const int d[2][6] = { {0, 0, -5, 8, 0, 0}, {0, 0, 0, 0, 0, 3} };
            printf("Ban tim duoc tai lieu hoc tap online.\n");
            return resolve2(money, health, energy, knowledge, social, progress, spent,
                "Hoc tai lieu", "Luu lai de sau", d);
        }
        case 11: {
            const int d[2][6] = { {0, 0, 0, 0, 8, 0}, {0, 0, 0, 5, 0, 0} };
            printf("Ban quen duoc mot nguoi ban moi.\n");
            return resolve2(money, health, energy, knowledge, social, progress, spent,
                "Tro chuyen", "Tro ve hoc bai", d);
        }
        case 12: {
            const int d[2][6] = { {-100, 0, 0, 0, 8, 0}, {0, 0, 0, 5, 0, 0} };
            printf("Ban be ru di ca phe.\n");
            return resolve2(money, health, energy, knowledge, social, progress, spent,
                "Di cung", "Tu choi", d);
        }
        case 13: {
            const int d[2][6] = { {0, 0, -8, 8, 5, 0}, {0, 0, 0, 5, 0, 0} };
            printf("Nhom hoc tap cua ban dang can nguoi ho tro.\n");
            return resolve2(money, health, energy, knowledge, social, progress, spent,
                "Tham gia", "Tu hoc", d);
        }
        case 14: {
            const int d[2][6] = { {0, 5, 0, 0, 0, 0}, {0, 0, -8, 5, 0, 0} };
            printf("Thoi tiet hom nay khong tot.\n");
            return resolve2(money, health, energy, knowledge, social, progress, spent,
                "O trong phong", "Van di hoc", d);
        }
        default: {
            const int d[2][6] = { {0, 5, -5, 0, 0, 0}, {0, 0, 0, 0, 3, 0} };
            printf("Phong cua ban qua bo bon.\n");
            return resolve2(money, health, energy, knowledge, social, progress, spent,
                "Don dep", "Bo qua", d);
        }
        }
    }
}
