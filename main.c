#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "functCall.h"
#include "events-ending-resolve.c" // resolveOptions, resolve3, recovery, endDay, study, socialAction, checkBottom, ending
#include "statusUpdate.c"          // showStatus, attend, action
#include "finance.c"               // pay, earn, bill, work
#include "health.c"                // meal
#include "academic.c"              // examScore, milestones
#include "events-2.c"              // eventHoaLac + 20 su kien
//#include "events.c"              // KHONG DUNG: trung ham dailyEvent va thieu events.h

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

//Nối vòng lặp ngày với file sự kiện đang dùng (events-2.c)
int dailyEvent(int day, int roll, int *money, int *health, int *energy,
    int *knowledge, int *social, int *progress, int *spent)
{
    int choice = eventHoaLac(day, roll, money, health, energy, knowledge,
        social, progress, spent);
    if (choice < 1 || choice > 3) { //sự kiện lỗi: báo ngay để thấy khi test
        printf("[LOI] Ngay %d: su kien tra ve %d.\n", day, choice);
    }
    return choice;
}

int main(void){
    unsigned int seed;
    int roll;
    int day = 1, money = 3000;
    int energy = 75, health = 80;
    int knowledge = 10, social = 50, progress = 0;
    int attended = 0;
    int earned = 0, spent = 0;
    int ws = -1, pt = -1, pe = -1, submitted = 0;
    int weekday;
    int choice = -1;
    int reason = PLAYING, slot, worked;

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
        choice = -1; worked = 0;
        roll = rand() % 3 + 1;
        if (day % 7 == 0) {
            weekday = 8;
        }
        else {
            weekday = (day % 7) + 1;
        }
        showStatus(day, weekday, money, health, energy, knowledge, social,
            progress, attended); //hiển thị trạng thái

        //Hóa đơn và ăn uống
        if (!bill(day, &money, &spent)) {
            reason = BROKE;
            break;
        }
        if (!meal(&money, &health, &energy, &spent)) {
            reason = BROKE;
            break;
        }
        reason = checkBottom(health, energy, knowledge, social);
        if (reason != PLAYING) break;

        //Hai khung hoạt động trong ngày
        for (slot = 1; slot <= 2; slot++) {
            printf("\nKhung %d/2\n", slot);
            if (slot == 1 && isSchoolDay(day)) {
                printf("1.Di hoc  2.Nghi hoc, chon hoat dong: ");
                choice = readNumber(1, 2);
                if (choice == 1) attend(&energy, &knowledge, &attended);
                else action(day, &money, &health, &energy, &knowledge,
                    &social, &progress, &worked, &earned, &spent);
            } else {
                action(day, &money, &health, &energy, &knowledge,
                    &social, &progress, &worked, &earned, &spent);
            }
            reason = checkBottom(health, energy, knowledge, social);
            if (reason != PLAYING) break;
        } //hết vòng 2 khung: sự kiện, cuối ngày chỉ chạy 1 lần/ngày

        //Sự kiện trong ngày
        if (reason == PLAYING) {
            choice = dailyEvent(day, roll, &money, &health, &energy,
                &knowledge, &social, &progress, &spent);
            reason = checkBottom(health, energy, knowledge, social);
        }
        //Mốc học tập và cập nhật cuối ngày
        if (reason == PLAYING) {
            milestones(day, knowledge, energy, progress,
                &ws, &pt, &pe, &submitted);
            endDay(&health, &energy, &social);
            reason = checkBottom(health, energy, knowledge, social);
        }
        if (reason == PLAYING) {
            printf("Het ngay %d: M=%d H=%d E=%d K=%d S=%d P=%d\n",
                day, money, health, energy, knowledge, social, progress);
            day++;
        }
    } //hết vòng 30 ngày

    //Báo cáo cuối game: nằm NGOÀI vòng while nên luôn chạy đúng 1 lần
    if (day == 31) day = 30;
    ending(day, reason, money, health, energy, knowledge, social, progress,
        attended, submitted, ws, pt, pe, earned, spent);
    return 0;
}
```[cite: 1, 2, 4, 5]

---

### 2. `events-2.c`

```c
/* events_hoalac.c - su kien Hoa Lac, moi su kien 3 lua chon.
   Thu tu cot: M H E K S P.
   Su kien thuong: 1 = tra tien hoi 1 chi so, 2 = mat 1 duoc 1,
   3 = mat nhieu duoc nhieu. */

/* ===== SU KIEN THUONG ===== */
int eventMatDien(int day, int *money, int *health, int *energy, int *knowledge,
    int *social, int *progress, int *spent)
{
    const int d[3][6] = {
        {-60, 0, 12, 0, 0, 0}, /* 1: M H E K S P */
        {0, -5, 0, 0, 8, 0}, /* 2: M H E K S P */
        {0, -6, -10, 3, 0, 6}, /* 3: M H E K S P */
    };

    printf("\n[Ngay %d] Dom mat dien giua trua nong!\n", day);
    return resolve3(money, health, energy, knowledge, social, progress, spent,
        "Ra quan co dieu hoa",
        "Ngoi hanh lang tam chuyen",
        "Vac laptop di bo ra thu vien", d);
}

int eventTroiNom(int day, int *money, int *health, int *energy, int *knowledge,
    int *social, int *progress, int *spent)
{
    const int d[3][6] = {
        {-40, 8, 0, 0, 0, 0}, /* 1: M H E K S P */
        {0, 0, 8, 0, -4, 0}, /* 2: M H E K S P */
        {0, 6, -12, 0, 6, -5}, /* 3: M H E K S P */
    };

    printf("\n[Ngay %d] Troi nom, quan ao mai khong kho!\n", day);
    return resolve3(money, health, energy, knowledge, social, progress, spent,
        "Mang ra tiem say",
        "Muon ban ao mac tam",
        "Giat lai ca dong, say quat ca toi", d);
}

int eventSinhNhat(int day, int *money, int *health, int *energy, int *knowledge,
    int *social, int *progress, int *spent)
{
    const int d[3][6] = {
        {-70, 0, 0, 0, 10, 0}, /* 1: M H E K S P */
        {0, 0, 0, 3, -5, 0}, /* 2: M H E K S P */
        {0, -6, -15, 0, 10, 3}, /* 3: M H E K S P */
    };

    printf("\n[Ngay %d] Toi nay sinh nhat ban cung Dom!\n", day);
    return resolve3(money, health, energy, knowledge, social, progress, spent,
        "Gop tien mua banh",
        "Vien co ban on bai",
        "Thau dem to chuc tiec bat ngo", d);
}

int eventDanBo(int day, int *money, int *health, int *energy, int *knowledge,
    int *social, int *progress, int *spent)
{
    const int d[3][6] = {
        {-25, 0, 6, 0, 0, 0}, /* 1: M H E K S P */
        {0, 0, 0, 0, 8, -3}, /* 2: M H E K S P */
        {0, 8, -12, 2, 6, -4}, /* 3: M H E K S P */
    };

    printf("\n[Ngay %d] Dan bo Hoa Lac dung chan giua duong!\n", day);
    return resolve3(money, health, energy, knowledge, social, progress, spent,
        "Goi xe om di duong vong",
        "Dung quay clip gui nhom",
        "Lua bo giup bac nong dan", d);
}

int eventSapWifi(int day, int *money, int *health, int *energy, int *knowledge,
    int *social, int *progress, int *spent)
{
    const int d[3][6] = {
        {-30, 0, 0, 0, 0, 6}, /* 1: M H E K S P */
        {0, 0, 0, -3, 10, 0}, /* 2: M H E K S P */
        {0, -4, -10, 4, 8, -3}, /* 3: M H E K S P */
    };

    printf("\n[Ngay %d] Wifi Dom sap dung luc can!\n", day);
    return resolve3(money, health, energy, knowledge, social, progress, spent,
        "Mua goi 4G",
        "Ru ca phong choi ma soi",
        "Tu mo sua router ca buoi", d);
}

int eventMeGoi(int day, int *money, int *health, int *energy, int *knowledge,
    int *social, int *progress, int *spent)
{
    const int d[3][6] = {
        {-35, 0, 10, 0, 0, 0}, /* 1: M H E K S P */
        {0, 0, 0, 0, -5, 6}, /* 2: M H E K S P */
        {0, -8, -12, 0, 8, 5}, /* 3: M H E K S P */
    };

    printf("\n[Ngay %d] Me goi video luc ban dang code!\n", day);
    return resolve3(money, health, energy, knowledge, social, progress, spent,
        "Dat do an, vua an vua noi chuyen",
        "Xin me goi sau",
        "Noi chuyen ca tieng roi code bu", d);
}

int eventMuoi(int day, int *money, int *health, int *energy, int *knowledge,
    int *social, int *progress, int *spent)
{
    const int d[3][6] = {
        {-50, 6, 0, 0, 0, 0}, /* 1: M H E K S P */
        {0, 0, -8, 3, 0, 0}, /* 2: M H E K S P */
        {0, 6, -15, 0, 6, -3}, /* 3: M H E K S P */
    };

    printf("\n[Ngay %d] Muoi Dom tan cong ca dem!\n", day);
    return resolve3(money, health, energy, knowledge, social, progress, spent,
        "Mua vot muoi",
        "Thuc duoi muoi, tien the on bai",
        "Tong ve sinh ca phong luc nua dem", d);
}

int eventMuaNgap(int day, int *money, int *health, int *energy, int *knowledge,
    int *social, int *progress, int *spent)
{
    const int d[3][6] = {
        {-30, 0, 8, 0, 0, 0}, /* 1: M H E K S P */
        {0, -6, 0, 0, 7, 0}, /* 2: M H E K S P */
        {0, -4, -12, 4, 3, -2}, /* 3: M H E K S P */
    };

    printf("\n[Ngay %d] Mua ngap duong den giang duong!\n", day);
    return resolve3(money, health, energy, knowledge, social, progress, spent,
        "Goi xe cho do met",
        "Loi bo cung dam ban",
        "Di vong tim duong kho, vua di vua on", d);
}

int eventKaraoke(int day, int *money, int *health, int *energy, int *knowledge,
    int *social, int *progress, int *spent)
{
    const int d[3][6] = {
        {-45, 0, 0, 0, 0, 7}, /* 1: M H E K S P */
        {0, 0, 0, 3, -4, 0}, /* 2: M H E K S P */
        {0, -5, -14, 0, 10, 3}, /* 3: M H E K S P */
    };

    printf("\n[Ngay %d] Phong ben mo karaoke am i!\n", day);
    return resolve3(money, health, energy, knowledge, social, progress, spent,
        "Ra quan ca phe ngoi lam bai",
        "Deo tai nghe, ngoi on bai",
        "Sang hat toi khuya cung ca tang", d);
}

int eventMeoDom(int day, int *money, int *health, int *energy, int *knowledge,
    int *social, int *progress, int *spent)
{
    const int d[3][6] = {
        {-20, 0, 0, 0, 7, 0}, /* 1: M H E K S P */
        {0, 0, -6, 0, 0, 5}, /* 2: M H E K S P */
        {0, 5, -12, 0, 8, -5}, /* 3: M H E K S P */
    };

    printf("\n[Ngay %d] Meo hoang chui vao phong ban!\n", day);
    return resolve3(money, health, energy, knowledge, social, progress, spent,
        "Mua pate cho meo an",
        "Be meo ra ngoai, lam bai",
        "Nhan nuoi tam, don dep ca buoi", d);
}

int eventTinhNguyen(int day, int *money, int *health, int *energy, int *knowledge,
    int *social, int *progress, int *spent)
{
    const int d[3][6] = {
        {-40, 0, 0, 0, 6, 0}, /* 1: M H E K S P */
        {0, 0, 10, 0, -5, 0}, /* 2: M H E K S P */
        {0, -4, -15, 2, 10, -3}, /* 3: M H E K S P */
    };

    printf("\n[Ngay %d] CLB can nguoi lam tinh nguyen ca ngay!\n", day);
    return resolve3(money, health, energy, knowledge, social, progress, spent,
        "Ung ho tien thay vi di",
        "Tu choi, o phong nghi",
        "Xung phong di ca ngay", d);
}

int eventHackathon(int day, int *money, int *health, int *energy, int *knowledge,
    int *social, int *progress, int *spent)
{
    const int d[3][6] = {
        {-30, 0, 8, 0, 0, 0}, /* 1: M H E K S P */
        {0, 0, 12, 0, -6, 0}, /* 2: M H E K S P */
        {0, -10, -20, 4, 6, 8}, /* 3: M H E K S P */
    };

    printf("\n[Ngay %d] CLB ru thi hackathon xuyen dem!\n", day);
    return resolve3(money, health, energy, knowledge, social, progress, spent,
        "Mua nuoc tang luc, xem co vu",
        "O nha ngu som",
        "Thuc trang cung team", d);
}

int eventDemNhac(int day, int *money, int *health, int *energy, int *knowledge,
    int *social, int *progress, int *spent)
{
    const int d[3][6] = {
        {-60, 0, 0, 0, 10, 0}, /* 1: M H E K S P */
        {0, 0, 0, 4, -6, 0}, /* 2: M H E K S P */
        {0, 6, -15, 0, 9, -4}, /* 3: M H E K S P */
    };

    printf("\n[Ngay %d] Dem nhac o truong, crush/nguoi thuong cung di!\n", day);
    return resolve3(money, health, energy, knowledge, social, progress, spent,
        "Mua ve di quay",
        "O phong on bai mot minh",
        "Xin vao hau can de xem mien phi", d);
}

int eventChayHo(int day, int *money, int *health, int *energy, int *knowledge,
    int *social, int *progress, int *spent)
{
    const int d[3][6] = {
        {-75, 12, 0, 0, 0, 0}, /* 1: M H E K S P */
        {0, 0, 8, 0, -4, 0}, /* 2: M H E K S P */
        {0, 10, -18, 0, 6, -4}, /* 3: M H E K S P */
    };

    printf("\n[Ngay %d] Lop to chuc chay bo quanh ho luc 5h sang!\n", day);
    return resolve3(money, health, energy, knowledge, social, progress, spent,
        "Mua giay chay moi roi di",
        "Trum chan ngu tiep",
        "Day chay ca vong voi lop", d);
}

/* ===== SU KIEN LON: phat nang hoac thuong khong mat gi ===== */
int bigSotCao(int day, int *money, int *health, int *energy, int *knowledge,
    int *social, int *progress, int *spent)
{
    const int d[3][6] = {
        {-80, 0, -6, 0, 0, -4}, /* 1: M H E K S P */
        {0, -15, -10, 0, 0, 0}, /* 2: M H E K S P */
        {0, -12, -20, 0, 0, 6}, /* 3: M H E K S P */
    };

    printf("\n=== SU KIEN LON ===\n[Ngay %d] Nua dem ban sot cao!\n", day);
    return resolve3(money, health, energy, knowledge, social, progress, spent,
        "Di vien kham",
        "Tu nam chiu o Dom",
        "Uong tam thuoc roi thuc chay deadline", d);
}

int bigHoanDeadline(int day, int *money, int *health, int *energy, int *knowledge,
    int *social, int *progress, int *spent)
{
    const int d[3][6] = {
        {0, 0, 0, 0, 0, 8}, /* 1: M H E K S P */
        {0, 10, 18, 0, 0, 0}, /* 2: M H E K S P */
        {0, 0, 8, 0, 10, 0}, /* 3: M H E K S P */
    };

    printf("\n=== SU KIEN LON ===\n[Ngay %d] Thay bao hoan deadline ca tuan!\n", day);
    return resolve3(money, health, energy, knowledge, social, progress, spent,
        "Tranh thu lam truoc bai",
        "Ngu bu cho da",
        "Ru ban di choi xa stress", d);
}

int bigMatCode(int day, int *money, int *health, int *energy, int *knowledge,
    int *social, int *progress, int *spent)
{
    const int d[3][6] = {
        {-80, 0, -8, 0, 0, -4}, /* 1: M H E K S P */
        {0, -10, -20, 3, 0, -10}, /* 2: M H E K S P */
        {0, 0, -8, 0, -18, -8}, /* 3: M H E K S P */
    };

    printf("\n=== SU KIEN LON ===\n[Ngay %d] O cung hong, mat sach code assignment!\n", day);
    return resolve3(money, health, energy, knowledge, social, progress, spent,
        "Mang di cuu du lieu",
        "Thuc dem code lai tu dau",
        "Nho ca nhom giup, no an tinh", d);
}

int bigVoDich(int day, int *money, int *health, int *energy, int *knowledge,
    int *social, int *progress, int *spent)
{
    const int d[3][6] = {
        {0, 0, 8, 0, 10, 0}, /* 1: M H E K S P */
        {0, 12, 15, 0, 0, 0}, /* 2: M H E K S P */
        {0, 0, 6, 2, 0, 8}, /* 3: M H E K S P */
    };

    printf("\n=== SU KIEN LON ===\n[Ngay %d] Doi cua Dom ban vo dich giai truong!\n", day);
    return resolve3(money, health, energy, knowledge, social, progress, spent,
        "An mung cung ca doi",
        "Ve ngu mot giac that ngon",
        "Hung khi len, ngoi vao code", d);
}

int bigCaiNhau(int day, int *money, int *health, int *energy, int *knowledge,
    int *social, int *progress, int *spent)
{
    const int d[3][6] = {
        {-80, 0, -8, 0, -4, 0}, /* 1: M H E K S P */
        {0, -6, 0, 0, -18, -5}, /* 2: M H E K S P */
        {0, -10, -18, 0, -5, -4}, /* 3: M H E K S P */
    };

    printf("\n=== SU KIEN LON ===\n[Ngay %d] Cai nhau to voi crush/nguoi thuong!\n", day);
    return resolve3(money, health, energy, knowledge, social, progress, spent,
        "Mua qua lam hoa",
        "Im lang, mac ke",
        "Nhan tin giai thich ca dem", d);
}

int bigTaiLieu(int day, int *money, int *health, int *energy, int *knowledge,
    int *social, int *progress, int *spent)
{
    const int d[3][6] = {
        {0, 0, 0, 4, 0, 6}, /* 1: M H E K S P */
        {0, 0, 0, 2, 10, 3}, /* 2: M H E K S P */
        {0, 8, 12, 0, 0, 4}, /* 3: M H E K S P */
    };

    printf("\n=== SU KIEN LON ===\n[Ngay %d] Anh chi khoa tren tang bo tai lieu xin!\n", day);
    return resolve3(money, health, energy, knowledge, social, progress, spent,
        "Tu minh nghien ngam",
        "Chia se cho ca nhom",
        "Doc luot, de danh suc", d);
}

/* Ngay 5, 10, ..., 30: su kien lon. Ngay khac: su kien thuong. */
int eventHoaLac(int day, int roll, int *money, int *health, int *energy,
    int *knowledge, int *social, int *progress, int *spent)
{
    if (day % 5 == 0) {
        switch (day / 5 - 1) {
        case 0:
            return bigSotCao(day, money, health, energy,
                knowledge, social, progress, spent);
        case 1:
            return bigHoanDeadline(day, money, health, energy,
                knowledge, social, progress, spent);
        case 2:
            return bigMatCode(day, money, health, energy,
                knowledge, social, progress, spent);
        case 3:
            return bigVoDich(day, money, health, energy,
                knowledge, social, progress, spent);
        case 4:
            return bigCaiNhau(day, money, health, energy,
                knowledge, social, progress, spent);
        default:
            return bigTaiLieu(day, money, health, energy,
                knowledge, social, progress, spent);
        }
    } else {
        switch ((day * 3 + roll) % 14) {
        case 0:
            return eventMatDien(day, money, health, energy,
                knowledge, social, progress, spent);
        case 1:
            return eventTroiNom(day, money, health, energy,
                knowledge, social, progress, spent);
        case 2:
            return eventSinhNhat(day, money, health, energy,
                knowledge, social, progress, spent);
        case 3:
            return eventDanBo(day, money, health, energy,
                knowledge, social, progress, spent);
        case 4:
            return eventSapWifi(day, money, health, energy,
                knowledge, social, progress, spent);
        case 5:
            return eventMeGoi(day, money, health, energy,
                knowledge, social, progress, spent);
        case 6:
            return eventMuoi(day, money, health, energy,
                knowledge, social, progress, spent);
        case 7:
            return eventMuaNgap(day, money, health, energy,
                knowledge, social, progress, spent);
        case 8:
            return eventKaraoke(day, money, health, energy,
                knowledge, social, progress, spent);
        case 9:
            return eventMeoDom(day, money, health, energy,
                knowledge, social, progress, spent);
        case 10:
            return eventTinhNguyen(day, money, health, energy,
                knowledge, social, progress, spent);
        case 11:
            return eventHackathon(day, money, health, energy,
                knowledge, social, progress, spent);
        case 12:
            return eventDemNhac(day, money, health, energy,
                knowledge, social, progress, spent);
        default:
            return eventChayHo(day, money, health, energy,
                knowledge, social, progress, spent);
        }
    }
}
```[cite: 4, 5]
