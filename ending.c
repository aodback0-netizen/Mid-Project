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

/* ====================================================================
   CAC HAM DUOI DAY LA BAN TAM THOI (file goc chi ghi chu "viet tiep").
   Nhom da co ban that thi thay the; ten + tham so khop functCall.h.
   ==================================================================== */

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
   THANG: song du 30 ngay, di hoc >= 18/22, nop Assignment dung han, PE >= 5.
   Moi cach thua co ket cuc rieng; thang chia 4 muc theo chi so cuoi game:
   kiet que (chi so thap nhat <= 30) / ngheo (tien <= 300) /
   hoan hao (H,E,K,S >= 70 va PE >= 8) / binh thuong. */
void ending(int day, int reason, int money, int health, int energy,
    int knowledge, int social, int progress, int attended, int submitted,
    int ws, int pt, int pe, int earned, int spent)
{
    int win = (reason == PLAYING && attended >= 18 && submitted && pe >= 5);
    int lowest = health;
    char lowName = 'H';

    if (energy < lowest)    { lowest = energy;    lowName = 'E'; }
    if (knowledge < lowest) { lowest = knowledge; lowName = 'K'; }
    if (social < lowest)    { lowest = social;    lowName = 'S'; }

    printf("\n========== BAO CAO CUOI GAME ==========\n");
    printf("Ngay %d | M=%d H=%d E=%d K=%d S=%d P=%d\n",
        day, money, health, energy, knowledge, social, progress);
    printf("Tien: 3000 + %d - %d = %d nghin\n", earned, spent, money);
    printf("Chuyen can: %d/22 | WS=%d PT=%d PE=%d (-1: chua thi)\n",
        attended, ws, pt, pe);
    printf("Nop AS: %s\n", submitted ? "Dung han" : "Khong dung han");

    if (win) {
        if (lowest <= 30) {
            printf("THANG: QUA MON NHUNG KIET QUE!\n");
            switch (lowName) {
            case 'H':
                printf("Ban du dieu kien qua mon, nhung suc khoe chi con %d.\n", lowest);
                printf("Ve nha, me bat nam nghi ca tuan va cam ban thuc khuya.\n");
                break;
            case 'E':
                printf("Ban qua mon, nhung nang luong chi con %d.\n", lowest);
                printf("Nhan ket qua xong, ban ngu mot mach den het ngay hom sau.\n");
                break;
            case 'K':
                printf("Ban qua mon, nhung kien thuc chi con %d.\n", lowest);
                printf("May man la chinh, ky sau chac phai hoc lai tu dau.\n");
                break;
            default:
                printf("Ban qua mon, nhung quan he xa hoi chi con %d.\n", lowest);
                printf("Thanh tich dep, nhung khong con ai de chia se.\n");
                break;
            }
        } else if (money <= 300) {
            printf("THANG: QUA MON, TUI THI THUNG!\n");
            printf("Ban qua mon voi %d nghin trong vi. Tuan cuoi chi con mi tom.\n", money);
        } else if (health >= 70 && energy >= 70 && knowledge >= 70 && social >= 70
            && pe >= 8) {
            printf("THANG: COC VANG HE MO PHONG!\n");
            printf("Chien than deadline. Hoc gioi, khoe, nhieu ban, vi van con tien.\n");
        } else {
            printf("THANG: COC SONG SOT!\n");
            printf("Khong hoan hao, nhung ban da song sot va qua mon o Hoa Lac.\n");
        }
        return;
    }

    switch (reason) {
    case BROKE:
        printf("THUA: HET TIEN!\n");
        printf("Ngay %d, vi tien khong con du chi phi thiet yeu. Ban phai goi me xin ve que.\n", day);
        break;
    case NO_HEALTH:
        printf("THUA: NHAP VIEN!\n");
        printf("Ngay %d, suc khoe ve 0. Ban ngat o hanh lang, xe cap cuu dua ve vien.\n", day);
        break;
    case NO_ENERGY:
        printf("THUA: KIET SUC!\n");
        printf("Ngay %d, nang luong ve 0. Ban guc xuong ban hoc, khong day noi nua.\n", day);
        break;
    case NO_KNOWLEDGE:
        printf("THUA: BI DINH CHI HOC!\n");
        printf("Ngay %d, kien thuc ve 0. Nha truong goi phu huynh len lam viec.\n", day);
        break;
    case NO_SOCIAL:
        printf("THUA: CO DON!\n");
        printf("Ngay %d, quan he xa hoi ve 0. Khong con ban be nao nhan tin cho ban.\n", day);
        break;
    default:
        if (attended < 18) {
            printf("THUA: BI CAM THI!\n");
            printf("Ban song du 30 ngay nhung nghi hoc qua nhieu, chi di %d/22 buoi.\n", attended);
        } else if (!submitted) {
            printf("THUA: TRE HAN ASSIGNMENT!\n");
            printf("Ban song du 30 ngay nhung Assignment chi xong %d%%, khong nop dung han.\n", progress);
        } else {
            printf("THUA: TRUOT PE!\n");
            printf("Ban song du 30 ngay nhung PE chi dat %d, can it nhat 5.\n", pe);
        }
        printf("Dieu kien con thieu:\n");
        if (attended < 18) printf("  - Di hoc %d/22 (can >= 18)\n", attended);
        if (!submitted)    printf("  - Chua nop Assignment dung han\n");
        if (pe < 5)        printf("  - PE %d (can >= 5)\n", pe);
        break;
    }
}
