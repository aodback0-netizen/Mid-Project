/* functCall.h - nguyen mau ham chung cua ca nhom.
   Day la ban CHUAN: ten ham, so luong va THU TU tham so phai giong het.
   Thu tu chi so luon la: money, health, energy, knowledge, social, progress
   (M H E K S P). Muon doi gi thi bao nguoi giu main sua file nay truoc. */
#ifndef FUNCTCALL_H
#define FUNCTCALL_H

int readNumber(int min, int max);
int clamp(int value);
int isSchoolDay(int day);
void showStatus(int day, int weekday, int money, int health, int energy,
    int knowledge, int social, int progress, int attended);
void ending(int day, int reason, int money, int health, int energy,
    int knowledge, int social, int progress, int attended, int submitted,
    int ws, int pt, int pe, int earned, int spent);
int action(int day, int *money, int *health, int *energy, int *knowledge,
    int *social, int *progress, int *worked, int *earned, int *spent);
int pay(int *money, int *spent, int price);
void earn(int *money, int *earned, int amount);
int bill(int day, int *money, int *spent);
int work(int *money, int *energy, int *worked, int *earned);
int meal(int *money, int *health, int *energy, int *spent);
int recovery(int choice, int *health, int *energy, int *social);
void endDay(int *health, int *energy, int *social);
void attend(int *energy, int *knowledge, int *attended);
int study(int choice, int day, int *energy, int *knowledge, int *progress);
int examScore(int knowledge, int energy, int fatigue);
void milestones(int day, int knowledge, int energy, int progress,
    int *ws, int *pt, int *pe, int *submitted);
int socialAction(int choice, int *money, int *energy, int *social, int *spent);
int resolveEvent(int day, int *money, int *health, int *energy,
    int *knowledge, int *social, int *progress, int *spent,
    int am, int ah, int ae, int ak, int as, int ap,
    int bm, int bh, int be, int bk, int bs, int bp);
int dailyEvent(int day, int roll, int *money, int *health, int *energy,
    int *knowledge, int *social, int *progress, int *spent);
void weekend(int day, int aCount, int *health, int *energy,
    int *knowledge, int *social);

/* Ham su kien cua tung nguoi: them nguyen mau vao day khi chot ten, dang:
int eventTen(int day, int roll, int *money, int *health, int *energy,
    int *knowledge, int *social, int *progress, int *spent);
*/
int eventHoaLac(int day, int roll, int *money, int *health, int *energy,
    int *knowledge, int *social, int *progress, int *spent);

#endif
