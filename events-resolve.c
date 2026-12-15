/* bosung.c - thay cho stub_tam.c: recovery, endDay, study, socialAction,
   checkBottom, ending */
#define PLAYING 0
#define BROKE 1
#define NO_HEALTH 2
#define NO_ENERGY 3
#define NO_KNOWLEDGE 4
#define NO_SOCIAL 5

int recovery(int choice, int *health, int *energy, int *social)
{
    (void)social;
    if (choice == 5) { *energy = clamp(*energy + 25); *health = clamp(*health + 3); }
    else if (choice == 6) { *health = clamp(*health + 6); *energy = clamp(*energy - 5); }
    else { *health = clamp(*health + 10); *energy = clamp(*energy - 15); }
    return 1;
}

/* Cuoi ngay: ngu hoi nang luong, nhung suc khoe va quan he hao dan */
void endDay(int *health, int *energy, int *social)
{
    *energy = clamp(*energy + 20);
    *health = clamp(*health - 2);
    *social = clamp(*social - 3);
    printf("Di ngu: E+20 H-2 S-3\n");
}

int study(int choice, int day, int *energy, int *knowledge, int *progress)
{
    (void)day;
    if (choice == 1) { *energy = clamp(*energy - 10); *knowledge = clamp(*knowledge + 6); }
    else if (choice == 2) {
        *energy = clamp(*energy - 12);
        *knowledge = clamp(*knowledge + 2);
        *progress = clamp(*progress + 10);
    } else {
        *energy = clamp(*energy - 10);
        *knowledge = clamp(*knowledge + 4);
        *progress = clamp(*progress + 5);
    }
    return 1;
}

int socialAction(int choice, int *money, int *energy, int *social, int *spent)
{
    int cost = 0, e = -3, s = 6;            /* 10. Tro chuyen */
    if (choice == 8) { cost = 30; e = -8; s = 10; }
    else if (choice == 9) { cost = 60; e = -5; s = 14; }
    else if (choice == 11) { cost = 20; e = 10; s = 3; }
    if (!pay(money, spent, cost)) { printf("Vi rong, chon cai khac.\n"); return 0; }
    *energy = clamp(*energy + e);
    *social = clamp(*social + s);
    return 1;
}

/* Chi so nao (tru tien) ve 0 la thua */
int checkBottom(int health, int energy, int knowledge, int social)
{
    if (health <= 0) return NO_HEALTH;
    if (energy <= 0) return NO_ENERGY;
    if (knowledge <= 0) return NO_KNOWLEDGE;
    if (social <= 0) return NO_SOCIAL;
    return PLAYING;
}

void ending(int day, int reason, int money, int health, int energy,
    int knowledge, int social, int progress, int attended, int submitted,
    int ws, int pt, int pe, int earned, int spent)
{
    printf("\n========== BAO CAO CUOI GAME ==========\n");
    printf("Ngay %d | M=%d H=%d E=%d K=%d S=%d P=%d\n",
        day, money, health, energy, knowledge, social, progress);
    printf("Tien: 3000 + %d - %d = %d nghin\n", earned, spent, money);
    printf("Chuyen can: %d/22 | WS=%d PT=%d PE=%d (-1: chua thi)\n",
        attended, ws, pt, pe);
    printf("Nop AS: %s\n\n", submitted ? "Dung han" : "Chua nop / tre");

    switch (reason) {
    case BROKE:
        printf("THUA: VI MONG HON DE CUONG!\n");
        printf("Ban nhin goi mi tom cuoi cung, goi mi tom cung nhin ban.\n");
        printf("Cuoc goi 'Me oi...' chinh thuc duoc thuc hien.\n");
        break;
    case NO_HEALTH:
        printf("THUA: COC NHAP VIEN!\n");
        printf("Co the ban gui don xin nghi, khong can ban duyet.\n");
        printf("Bac si hoi an gi, ban dap 'deadline'. Bac si im lang rat lau.\n");
        break;
    case NO_ENERGY:
        printf("THUA: PIN 0%%, KHONG TIM THAY SAC!\n");
        printf("Ban ngu gat giua cau thang Alpha va duoc tuong la tuong trang tri.\n");
        printf("Dan bo di ngang cung phai ne.\n");
        break;
    case NO_KNOWLEDGE:
        printf("THUA: NAO DA FORMAT!\n");
        printf("Thay hoi 1 + 1, ban xin phep hoi lai ChatGPT.\n");
        printf("printf(\"Hello World\") cua ban bao 47 loi. Mot ky luc moi.\n");
        break;
    case NO_SOCIAL:
        printf("THUA: NGUOI VO HINH HOA LAC!\n");
        printf("Ban cung phong tuong ban chuyen di va da treo do len giuong ban.\n");
        printf("Tin nhan moi nhat la cua tong dai, va ban da tra loi no.\n");
        break;
    default:
        if (attended >= 18 && submitted && pe >= 5) {
            printf("THANG: COC SONG SOT!\n");
            printf("COC VANG HE MO PHONG! Chien than deadline, me tu hao.\n");
        } else {
            printf("THUA: SONG SOT NHUNG HEN GAP LAI KY SAU!\n");
            printf("Thieu:%s%s%s\n", attended < 18 ? " [chuyen can]" : "",
                submitted ? "" : " [assignment]", pe < 5 ? " [diem PE]" : "");
            printf("Phong dao tao da danh san cho ban mot cho ngoi quen thuoc.\n");
        }
    }
}
