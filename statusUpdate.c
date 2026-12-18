#include <stdio.h>
#include "functCall.h"

//In ra trạng thái hiện tại (chỉ đọc nên nhận const Player *)
void showStatus(int day, int weekday, const Player *p){
    if (weekday != 8){
        printf("\n========== DAY %02d / 30 | THU %d ==========\n", day, weekday);
    }
    else {
        printf("\n========== DAY %02d / 30 | CHU NHAT ==========\n", day);
    }
    printf("Money = %d nghin | Health = %d | Energy = %d | Knowledge = %d | Social = %d\n",
        p->money, p->health, p->energy, p->knowledge, p->social);
    printf("Progress = %d%% | Hoc = %d/22\n", p->progress, p->attended);
}
// Kiểm tra có attend buổi học hay không
void attend(Player *p)
{
    p->energy = clamp(p->energy - 12);
    p->knowledge = clamp(p->knowledge + 3);
    p->attended++;
}
// Hàm thực hiện các hành động trong ngày
int action(int day, Player *p)
{
    int choice, ok;
    do {
        printf("\nM=%d H=%d E=%d K=%d S=%d P=%d\n",
            p->money, p->health, p->energy, p->knowledge, p->social, p->progress);
        printf("\n1.On PRF  2.Code AS  3.Hoc nhom  4.Lam them\n");
        printf("5.Nghi Dom  6.Di bo  7.Vovinam  8.CLB\n");
        printf("9.Hen ban  10.Tro chuyen  11.Giai tri (50k)  0.Luu va thoat\n");
        printf("Chon hoat dong: ");
        choice = readNumber(0, 11);
        if (choice == 0) {
            return 0;
        }
        if (choice <= 3) {
            ok = study(choice, day, p);
        } else if (choice == 4) {
            ok = work(p);
        } else if (choice <= 7) {
            ok = recovery(choice, p);
        } else {
            ok = socialAction(choice, p);
        }
        if (!ok) printf("Khong du dieu kien. Chon lai, khong mat luot.\n");
    } while (!ok);
    return 1;
}
