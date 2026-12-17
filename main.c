#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "functCall.h"
#include "resolve.c"               // resolveOptions, resolve2, resolve3
#include "ending.c"                // PLAYING.., checkBottom, endDay, study, recovery, socialAction, ending
#include "statusUpdate.c"          // showStatus, attend, action
#include "finance.c"               // pay, earn, bill, work
#include "health.c"                // meal
#include "academic.c"              // examScore, milestones
#include "events.c"                // eventBasic + eventHoaLac + cac su kien
#include "weekend.c"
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

//Nối vòng lặp ngày với file sự kiện đang dùng (events-2.c)
int dailyEvent(int day, int roll, Player *p)
{
    int choice;
    //Ngay 5, 10, ..., 30 luon la su kien lon cua events-2.c.
    //Ngay khac: tung ngau nhien giua 2 file.
    if (day % 5 != 0 && rand() % 2 == 0) {
        choice = eventBasic(day, roll, p);
    } else {
        choice = eventHoaLac(day, roll, p);
    }
    if (choice < 1 || choice > 3) {
        printf("[LOI] Ngay %d: su kien tra ve %d.\n", day, choice);
    }
    return choice;
}

int main(void){
    Player player;   //toàn bộ chỉ số của người chơi
    unsigned int seed;
    int roll;
    int day = 1;
    int weekStart = 0;
    int weekday;
    int choice = -1;
    int reason = PLAYING, slot;

    initPlayer(&player);

    printf("HOLA SURVIVAL v2.0 - 30 ngay song sot o Hoa Lac\n");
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
    choice = readNumber(1, 2);
    if (choice == 1)
    {
        printf("Crush va ban be se gui tin nhan.\n");
    }
    else {
        printf("Nguoi thuong va ban be se gui tin nhan.\n");
    }

    while (day <= 30 && reason == PLAYING) {
        choice = -1; player.worked = 0;
        roll = rand() % 3 + 1;
        if (day % 7 == 0) {
            weekday = 8;
        }
        else {
            weekday = (day % 7) + 1;
        }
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
        //Hai khung hoạt động trong ngày
        for (slot = 1; slot <= 2; slot++) {
            printf("\nKhung %d/2\n", slot);
            if (slot == 1 && isSchoolDay(day)) {
                printf("1.Di hoc  2.Nghi hoc, chon hoat dong: ");
                choice = readNumber(1, 2);
                if (choice == 1) attend(&player);
                else action(day, &player);
            } else {
                action(day, &player);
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
        }
    } //hết vòng 30 ngày

    //Báo cáo cuối game: nằm NGOÀI vòng while nên luôn chạy đúng 1 lần
    if (day == 31) day = 30;
    ending(day, reason, &player);
    printf("\nNhan Enter de thoat...");
    getchar();
    return 0;
}
