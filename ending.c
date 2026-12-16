/* ending.c - trang thai ket thuc + cac ham con thieu cua nhom:
   checkBottom, endDay, study, recovery, socialAction, ending. */
#include <stdio.h>
#include "functCall.h"

#define PLAYING 0
#define BROKE 1
#define NO_HEALTH 2
#define NO_ENERGY 3
#define NO_KNOWLEDGE 4
#define NO_SOCIAL 5

//CAC HAM DUOI DAY LA BAN TAM THOI (file goc chi ghi chu "viet tiep").
//Nhom da co ban that thi thay the; ten + tham so khop functCall.h.

/* Het chi so nao <= 0 la thua. Tra ve ly do hoac PLAYING. */
int checkBottom(int health, int energy, int knowledge, int social)
{
    if (health <= 0) return NO_HEALTH;
    if (energy <= 0) return NO_ENERGY;
    if (knowledge <= 0) return NO_KNOWLEDGE;
    if (social <= 0) return NO_SOCIAL;
    return PLAYING;
}

/* Cuoi ngay: ngu lay lai suc, ban be xa dan. */
void endDay(int *health, int *energy, int *social)
{
    *health = clamp(*health + 1);
    *energy = clamp(*energy + 25);
    *social = clamp(*social - 3);
}

/* choice 1 = On PRF, 2 = Code AS, 3 = Hoc nhom. Tra ve 0 neu khong du nang luong. */
int study(int choice, int day, int *energy, int *knowledge, int *progress)
{
    int cost = choice == 1 ? 12 : (choice == 2 ? 15 : 10);

    (void)day;
    if (*energy <= cost) {
        printf("Can hon %d nang luong (dang co %d).\n", cost, *energy);
        return 0;
    }
    *energy -= cost;
    if (choice == 1) {
        *knowledge = clamp(*knowledge + 8);
    } else if (choice == 2) {
        *knowledge = clamp(*knowledge + 2);
        *progress = clamp(*progress + 8);
    } else {
        *knowledge = clamp(*knowledge + 5);
        *progress = clamp(*progress + 3);
    }
    return 1;
}

/* choice 5 = Nghi Dom, 6 = Di bo, 7 = Vovinam. */
int recovery(int choice, int *health, int *energy, int *social)
{
    if (choice == 5) {
        *energy = clamp(*energy + 20);
        *health = clamp(*health + 3);
    } else if (choice == 6) {
        if (*energy <= 5) { printf("Qua met de di bo.\n"); return 0; }
        *energy -= 5;
        *health = clamp(*health + 5);
        *social = clamp(*social + 2);
    } else {
        if (*energy <= 12) { printf("Khong du suc tap Vovinam.\n"); return 0; }
        *energy -= 12;
        *health = clamp(*health + 8);
        *social = clamp(*social + 3);
    }
    return 1;
}

/* choice 8 = CLB, 9 = Hen ban (150k), 10 = Tro chuyen, 11 = Giai tri (50k). */
int socialAction(int choice, int *money, int *energy, int *social, int *spent)
{
    int cost = choice == 8 ? 8 : (choice == 9 ? 8 : (choice == 10 ? 3 : 0));

    if (*energy <= cost) {
        printf("Khong du nang luong.\n");
        return 0;
    }
    if (choice == 9 && !pay(money, spent, 150)) {
        printf("Khong du 150 nghin de hen ban.\n");
        return 0;
    }
    if (choice == 11 && !pay(money, spent, 50)) {
        printf("Khong du 50 nghin de giai tri.\n");
        return 0;
    }
    *energy = clamp(*energy - cost);
    if (choice == 8) *social = clamp(*social + 8);
    else if (choice == 9) *social = clamp(*social + 12);
    else if (choice == 10) *social = clamp(*social + 5);
    else {
        *energy = clamp(*energy + 5);
        *social = clamp(*social + 4);
    }
    return 1;
}

/* Bao cao cuoi game theo Project Plan muc 6 / 6.1.
   THANG: song du 30 ngay, di hoc >= 18/22, nop Assignment dung han, PE >= 5. */
void ending(int day, int reason, int money, int health, int energy,
    int knowledge, int social, int progress, int attended, int submitted,
    int ws, int pt, int pe, int earned, int spent)
{
    int win = (reason == PLAYING && attended >= 18 && submitted && pe >= 5);

    printf("\n========== BAO CAO CUOI GAME ==========\n");
    printf("Ngay %d | M=%d H=%d E=%d K=%d S=%d P=%d\n",
        day, money, health, energy, knowledge, social, progress);
    printf("Tien: 3000 + %d - %d = %d nghin\n", earned, spent, money);
    printf("Chuyen can: %d/22 | WS=%d PT=%d PE=%d (-1: chua thi)\n",
        attended, ws, pt, pe);
    printf("Nop AS: %s\n", submitted ? "Dung han" : "Khong dung han");

    if (win) {
        printf("THANG: COC SONG SOT!\n");
        return;
    }
    printf("THUA: ");
    switch (reason) {
    case BROKE:        printf("het tien cho chi phi thiet yeu.\n"); break;
    case NO_HEALTH:    printf("suc khoe ve 0.\n"); break;
    case NO_ENERGY:    printf("kiet suc (nang luong ve 0).\n"); break;
    case NO_KNOWLEDGE: printf("kien thuc ve 0.\n"); break;
    case NO_SOCIAL:    printf("quan he xa hoi ve 0.\n"); break;
    default:
        printf("song du 30 ngay nhung chua dat:\n");
        if (attended < 18) printf("  - Di hoc %d/22 (can >= 18)\n", attended);
        if (!submitted)    printf("  - Chua nop Assignment dung han\n");
        if (pe < 5)        printf("  - PE %d (can >= 5)\n", pe);
        break;
    }
}
