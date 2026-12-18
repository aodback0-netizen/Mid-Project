#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "functCall.h"
#include "events.h"
#include "savegame.h"
#include "resolve.c"               // resolveOptions, resolve2, resolve3
#include "ending.c"                // PLAYING.., checkBottom, endDay, study, recovery, socialAction, ending
#include "statusUpdate.c"          // showStatus, attend, action
#include "finance.c"               // pay, earn, bill, work
#include "health.c"                // meal
#include "academic.c"              // examScore, milestones
#include "events_bin.c"            // su kien luu file nhi phan + logic chay moi
#include "savegame.c"              // luu/tai van choi (New Game / Load Game)
#include "weekend.c"

static EventData *gEvents = NULL;
static int gEventCount = 0;

static void freeEvents(void)
{
    free(gEvents);
    gEvents = NULL;
    gEventCount = 0;
}
int readNumber(int min, int max){ //Kiểm soát input của người dùng
    int c, value, valid, digits;
    do {
        valid = 1;
        digits = 0;
        value = 0;
        while ((c = getchar()) != '\n' && c != EOF) {
            if (c >= '0' && c <= '9' && value <= 99999999) { //tối đa 9 chữ số, không tràn int
                value = value * 10 + (c - '0');
                digits++;
            } else {
                valid = 0;
            }
        }
        if (c == EOF && digits == 0) { //hết dữ liệu nhập: thoát, không lặp vô hạn
            printf("\nHet du lieu. Ket thuc chuong trinh.\n");
            freeEvents();
            exit(0);
        }
        if (digits == 0 || value < min || value > max) {
            valid = 0;
        }
        if (!valid) {
            printf("Gia tri khong hop le (%d..%d). Vui long nhap lai: ", min, max);
        }
    } while (!valid);
    return value;
}

int clamp(int value){ //Kiểm tra giới hạn của giá trị
    if (value < 0) {
        return 0;
    } else if (value > 100) {
        return 100;
    } else {
        return value;
    }
}

int isSchoolDay(int day)
{
    return (day - 1) % 7 < 5;
}

//Gán chỉ số ban đầu cho người chơi (plan mục 5)
void initPlayer(Player *p)
{
    p->money = 3000;
    p->health = 80;
    p->energy = 75;
    p->knowledge = 10;
    p->social = 50;
    p->progress = 0;
    p->attended = 0;
    p->earned = 0;
    p->spent = 0;
    p->worked = 0;
    p->ws = -1;
    p->pt = -1;
    p->pe = -1;
    p->submitted = 0;
}

//Nối vòng lặp ngày với hệ thống sự kiện nhị phân (events_bin.c)
int dailyEvent(int day, int roll, Player *p)
{
    return dailyEventBinary(day, roll, p, gEvents, gEventCount);
}

static void updateAndSave(SaveData *s, const Player *p, unsigned int seed,
    int day, int weekStart, int relationship, int slot, int roll)
{
    s->player = *p;
    s->seed = seed;
    s->day = day;
    s->weekStart = weekStart;
    s->relationship = relationship;
    s->slot = slot;
    s->roll = roll;
    saveGame(SAVE_GAME_FILE, s);
}

static int exitWithSave(SaveData *s, const Player *p, unsigned int seed,
    int day, int weekStart, int relationship, int slot, int roll)
{
    updateAndSave(s, p, seed, day, weekStart, relationship, slot, roll);
    printf("Da luu tien trinh vao %s (Ngay %d/30, Khung %d/2). Hen gap lai!\n",
        SAVE_GAME_FILE, day, slot);
    freeEvents();
    return 0;
}

//Chờ người chơi nhấn Enter (đọc bỏ cả dòng để không dính sang lần nhập sau)
static void waitEnter(void)
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}

int main(void){
    Player player;   //toàn bộ chỉ số của người chơi
    SaveData save;
    unsigned int seed;
    int roll;
    int day;
    int weekStart;
    int weekday;
    int choice;
    int relationship;
    int resumeSlot;
    int hasSave;
    int won;
    int reason, slot, startSlot;

    gEvents = ensureEventsBinary(EVENTS_BIN_FILE, &gEventCount);
    if (gEvents == NULL || gEventCount <= 0) {
        printf("[LOI] Khong the khoi tao/doc file su kien nhi phan %s.\n", EVENTS_BIN_FILE);
        return 1;
    }

    while (1) { //menu chính: chỉ thoát khi chọn 0, lưu và thoát, hoặc thắng
        //Mỗi lần quay lại menu là một ván mới: đặt lại các biến của ván
        day = 1;
        weekStart = 0;
        roll = 0;
        choice = -1;
        relationship = 1;
        resumeSlot = 0;
        reason = PLAYING;

        printf("HOLA SURVIVAL v2.0 - 30 ngay song sot o Hoa Lac\n");
        hasSave = loadGame(SAVE_GAME_FILE, &save);
        printf("1. New Game (Choi moi)\n");
        printf("2. Load Game (Choi tiep)\n");
        if (hasSave) {
            printSaveSummary(&save);
        } else {
            printf("  [Chua co file save]\n");
        }
        printf("0. Thoat game\n");
        printf("Chon 0..2: ");
        choice = readNumber(0, 2);
        if (choice == 0) {
            freeEvents();
            printf("Hen gap lai!\n");
            return 0;
        }
        if (choice == 2 && !hasSave) {
            printf("Khong co file save hop le. Bat dau New Game!\n");
            choice = 1;
        }

        if (choice == 2) {
            player = save.player;
            seed = save.seed;
            day = save.day;
            weekStart = save.weekStart;
            relationship = save.relationship;
            resumeSlot = save.slot;
            roll = save.roll;
            srand(seed + (unsigned int)day * 131u + (unsigned int)resumeSlot);
            printf("Da tai file save: Ngay %d/30 (Seed: %u)\n", day, seed);
            if (relationship == 1) {
                printf("Boi canh: Doc than/crush - Crush va ban be se gui tin nhan.\n");
            } else {
                printf("Boi canh: Co nguoi yeu - Nguoi thuong va ban be se gui tin nhan.\n");
            }
        } else {
            deleteSaveGame(SAVE_GAME_FILE);
            initPlayer(&player);
            printf("Me chuyen 3 trieu dong roi nhe. Hoc hanh tu te!\n");
            printf("Seed 0 = tu dong; 1..999999999 = lap lai demo: ");
            seed = (unsigned int)readNumber(0, 999999999);
            if (seed == 0)
            {
                //giữ seed trong 1..999999999 để nhập lại được khi cần chơi lại ván này
                seed = (unsigned int)(time(NULL) % 999999999) + 1;
            }
            srand(seed);
            printf("Seed: %u\n", seed);
            printf("Boi canh: 1.Doc than/crush  2.Co nguoi yeu: ");
            relationship = readNumber(1, 2);
            if (relationship == 1)
            {
                printf("Crush va ban be se gui tin nhan.\n");
            }
            else {
                printf("Nguoi thuong va ban be se gui tin nhan.\n");
            }
            updateAndSave(&save, &player, seed, day, weekStart, relationship, 0, 0);
        }

        while (day <= 30 && reason == PLAYING) {
            choice = -1;
            if (day % 7 == 0) {
                weekday = 8;
            }
            else {
                weekday = (day % 7) + 1;
            }

            if (resumeSlot == 0) {
                player.worked = 0;
                roll = rand() % 3 + 1;
                updateAndSave(&save, &player, seed, day, weekStart, relationship, 0, roll);
                showStatus(day, weekday, &player); //hiển thị trạng thái

                //Hóa đơn và ăn uống
                if (!bill(day, &player)) {
                    reason = BROKE;
                    break;
                }
                if (!meal(&player)) {
                    reason = BROKE;
                    break;
                }
                reason = checkBottom(&player);
                if (reason != PLAYING) break;
                //Chủ nhật
                if (day % 7 == 0) {
                    weekend(day, player.attended - weekStart, &player);
                    weekStart = player.attended;
                }
                startSlot = 1;
            } else {
                showStatus(day, weekday, &player);
                printf("[Tiep tuc Ngay %d - Khung %d/2]\n", day, resumeSlot);
                startSlot = resumeSlot;
                resumeSlot = 0;
                if (roll < 1 || roll > 3) {
                    roll = rand() % 3 + 1;
                }
            }

            //Hai khung hoạt động trong ngày
            for (slot = startSlot; slot <= 2; slot++) {
                updateAndSave(&save, &player, seed, day, weekStart, relationship, slot, roll);
                printf("\nKhung %d/2\n", slot);
                if (slot == 1 && isSchoolDay(day)) {
                    printf("1.Di hoc  2.Nghi hoc, chon hoat dong  0.Luu va thoat: ");
                    choice = readNumber(0, 2);
                    if (choice == 0) {
                        return exitWithSave(&save, &player, seed, day, weekStart, relationship, slot, roll);
                    } else if (choice == 1) {
                        attend(&player);
                    } else if (!action(day, &player)) {
                        return exitWithSave(&save, &player, seed, day, weekStart, relationship, slot, roll);
                    }
                } else {
                    if (!action(day, &player)) {
                        return exitWithSave(&save, &player, seed, day, weekStart, relationship, slot, roll);
                    }
                }
                reason = checkBottom(&player);
                if (reason != PLAYING) break;
            } //hết vòng 2 khung: sự kiện, cuối ngày chỉ chạy 1 lần/ngày

            //Sự kiện trong ngày
            if (reason == PLAYING) {
                dailyEvent(day, roll, &player); //tiền thưởng đã đi qua earn() trong resolveOptions
                reason = checkBottom(&player);
            }
            //Mốc học tập và cập nhật cuối ngày
            if (reason == PLAYING) {
                milestones(day, &player);
                endDay(&player);
                reason = checkBottom(&player);
            }
            if (reason == PLAYING) {
                printf("Het ngay %d: M=%d H=%d E=%d K=%d S=%d P=%d\n",
                    day, player.money, player.health, player.energy,
                    player.knowledge, player.social, player.progress);
                day++;
                if (day <= 30) {
                    updateAndSave(&save, &player, seed, day, weekStart, relationship, 0, 0);
                }
            }
        } //hết vòng 30 ngày

        //Báo cáo cuối game: nằm NGOÀI vòng while nên luôn chạy đúng 1 lần mỗi ván
        deleteSaveGame(SAVE_GAME_FILE); //ván đã kết thúc (thắng hay thua) thì xóa file save
        if (day == 31) day = 30;
        won = ending(day, reason, &player);
        {
            //Thua: quay về menu chính để chơi lại
            printf("\nNhan Enter de quay ve menu chinh...");
            waitEnter();
            continue;
        }
        freeEvents();
        printf("\nNhan Enter de thoat...");
        getchar();
        return 0;
    } //hết vòng menu
}
