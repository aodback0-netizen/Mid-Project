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
int checkBottom(const Player *p)
{
    if (p->health <= 0) return NO_HEALTH;
    if (p->energy <= 0) return NO_ENERGY;
    if (p->knowledge <= 0) return NO_KNOWLEDGE;
    if (p->social <= 0) return NO_SOCIAL;
    return PLAYING;
}

/* Cuoi ngay: ngu lay lai suc, ban be xa dan. */
void endDay(Player *p)
{
    p->health = clamp(p->health + 1);
    p->energy = clamp(p->energy + 25);
    p->social = clamp(p->social - 3);
}

/* choice 1 = On PRF, 2 = Code AS, 3 = Hoc nhom. Tra ve 0 neu khong du nang luong. */
int study(int choice, int day, Player *p)
{
    int cost = choice == 1 ? 12 : (choice == 2 ? 15 : 10);

    (void)day;
    if (p->energy <= cost) {
        printf("Can hon %d nang luong (dang co %d).\n", cost, p->energy);
        return 0;
    }
    p->energy -= cost;
    if (choice == 1) {
        p->knowledge = clamp(p->knowledge + 8);
    } else if (choice == 2) {
        p->knowledge = clamp(p->knowledge + 2);
        p->progress = clamp(p->progress + 8);
    } else {
        p->knowledge = clamp(p->knowledge + 5);
        p->progress = clamp(p->progress + 3);
    }
    return 1;
}

/* choice 5 = Nghi Dom, 6 = Di bo, 7 = Vovinam. */
int recovery(int choice, Player *p)
{
    if (choice == 5) {
        p->energy = clamp(p->energy + 20);
        p->health = clamp(p->health + 3);
    } else if (choice == 6) {
        if (p->energy <= 5) { printf("Qua met de di bo.\n"); return 0; }
        p->energy -= 5;
        p->health = clamp(p->health + 5);
        p->social = clamp(p->social + 2);
    } else {
        if (p->energy <= 12) { printf("Khong du suc tap Vovinam.\n"); return 0; }
        p->energy -= 12;
        p->health = clamp(p->health + 8);
        p->social = clamp(p->social + 3);
    }
    return 1;
}

/* choice 8 = CLB, 9 = Hen ban (150k), 10 = Tro chuyen, 11 = Giai tri (50k). */
int socialAction(int choice, Player *p)
{
    int cost = choice == 8 ? 8 : (choice == 9 ? 8 : (choice == 10 ? 3 : 0));

    if (p->energy <= cost) {
        printf("Khong du nang luong.\n");
        return 0;
    }
    if (choice == 9 && !pay(p, 150)) {
        printf("Khong du 150 nghin de hen ban.\n");
        return 0;
    }
    if (choice == 11 && !pay(p, 50)) {
        printf("Khong du 50 nghin de giai tri.\n");
        return 0;
    }
    p->energy = clamp(p->energy - cost);
    if (choice == 8) p->social = clamp(p->social + 8);
    else if (choice == 9) p->social = clamp(p->social + 12);
    else if (choice == 10) p->social = clamp(p->social + 5);
    else {
        p->energy = clamp(p->energy + 5);
        p->social = clamp(p->social + 4);
    }
    return 1;
}

/* Bao cao cuoi game theo Project Plan muc 6 / 6.1.
   THANG: song du 30 ngay, di hoc >= 18/22, nop Assignment dung han, PE >= 5.
   Moi cach thua co ket cuc rieng; thang chia 4 muc theo chi so cuoi game:
   kiet que (chi so thap nhat <= 30) / ngheo (tien <= 300) /
   hoan hao (H,E,K,S >= 70 va PE >= 8) / binh thuong.
   Tra ve 1 neu THANG, 0 neu THUA (main dung de quyet dinh ve menu hay thoat). */
int ending(int day, int reason, const Player *p)
{
    int win = (reason == PLAYING && p->attended >= 18 && p->submitted && p->pe >= 5);
    int lowest = p->health;
    char lowName = 'H';

    if (p->energy < lowest)    { lowest = p->energy;    lowName = 'E'; }
    if (p->knowledge < lowest) { lowest = p->knowledge; lowName = 'K'; }
    if (p->social < lowest)    { lowest = p->social;    lowName = 'S'; }

    printf("\n========== BAO CAO CUOI GAME ==========\n");
    printf("Ngay %d | M=%d H=%d E=%d K=%d S=%d P=%d\n",
        day, p->money, p->health, p->energy, p->knowledge, p->social, p->progress);
    printf("Tien: 3000 + %d - %d = %d nghin\n", p->earned, p->spent, p->money);
    printf("Chuyen can: %d/22 | WS=%d PT=%d PE=%d (-1: chua thi)\n",
        p->attended, p->ws, p->pt, p->pe);
    printf("Nop AS: %s\n", p->submitted ? "Dung han" : "Khong dung han");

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
        } else if (p->money <= 300) {
            printf("THANG: QUA MON, TUI THI THUNG!\n");
            printf("Ban qua mon voi %d nghin trong vi. Tuan cuoi chi con mi tom.\n", p->money);
        } else if (p->health >= 70 && p->energy >= 70 && p->knowledge >= 70
            && p->social >= 70 && p->pe >= 8) {
            printf("THANG: COC VANG HE MO PHONG!\n");
            printf("Chien than deadline. Hoc gioi, khoe, nhieu ban, vi van con tien.\n");
        } else {
            printf("THANG: COC SONG SOT!\n");
            printf("Khong hoan hao, nhung ban da song sot va qua mon o Hoa Lac.\n");
        }
        return 1;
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
        if (p->attended < 18) {
            printf("THUA: BI CAM THI!\n");
            printf("Ban song du 30 ngay nhung nghi hoc qua nhieu, chi di %d/22 buoi.\n", p->attended);
        } else if (!p->submitted) {
            printf("THUA: TRE HAN ASSIGNMENT!\n");
            printf("Ban song du 30 ngay nhung Assignment chi xong %d%%, khong nop dung han.\n", p->progress);
        } else {
            printf("THUA: TRUOT PE!\n");
            printf("Ban song du 30 ngay nhung PE chi dat %d, can it nhat 5.\n", p->pe);
        }
        printf("Dieu kien con thieu:\n");
        if (p->attended < 18) printf("  - Di hoc %d/22 (can >= 18)\n", p->attended);
        if (!p->submitted)    printf("  - Chua nop Assignment dung han\n");
        if (p->pe < 5)        printf("  - PE %d (can >= 5)\n", p->pe);
        break;
    }
    return 0;
}
