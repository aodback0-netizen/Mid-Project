/* functCall.h - kieu du lieu va nguyen mau ham chung cua ca nhom.
   Day la ban CHUAN: ten ham, so luong va thu tu tham so phai giong het.
   Moi chi so cua nguoi choi nam trong struct Player; ham nao can doi
   chi so thi nhan Player *p (con tro), ham chi doc thi nhan const Player *p.
   Muon doi gi thi bao nguoi giu main sua file nay truoc. */
#ifndef FUNCTCALL_H
#define FUNCTCALL_H

/* Du lieu cua nguoi choi */
typedef struct {
    int money;      /* tien (nghin dong) */
    int health;     /* H: suc khoe 0..100 */
    int energy;     /* E: nang luong 0..100 */
    int knowledge;  /* K: kien thuc 0..100 */
    int social;     /* S: quan he 0..100 */
    int progress;   /* P: tien do Assignment 0..100 */
    int attended;   /* so buoi da di hoc */
    int earned;     /* tong tien kiem duoc */
    int spent;      /* tong tien da chi */
    int worked;     /* 1 neu hom nay da lam them */
    int ws, pt, pe; /* diem Workshop, Progress Test, Practical Exam (-1: chua thi) */
    int submitted;  /* 1 neu nop Assignment dung han */
} Player;

int readNumber(int min, int max);
int clamp(int value);
int isSchoolDay(int day);
void initPlayer(Player *p);
void showStatus(int day, int weekday, const Player *p);
int ending(int day, int reason, const Player *p); /* 1 = thang, 0 = thua */
int checkBottom(const Player *p);
int action(int day, Player *p);
int pay(Player *p, int price);
void earn(Player *p, int amount);
int bill(int day, Player *p);
int work(Player *p);
int meal(Player *p);
int recovery(int choice, Player *p);
void endDay(Player *p);
void attend(Player *p);
int study(int choice, int day, Player *p);
int examScore(int knowledge, int energy, int fatigue);
void milestones(int day, Player *p);
int socialAction(int choice, Player *p);
int resolveOptions(int n, Player *p, const char * const text[], const int d[][6]);
int resolve2(Player *p, const char *t1, const char *t2, const int d[2][6]);
int resolve3(Player *p, const char *t1, const char *t2, const char *t3,
    const int d[3][6]);
int dailyEvent(int day, int roll, Player *p);
int eventBasic(int day, int roll, Player *p);
int eventHoaLac(int day, int roll, Player *p);
void weekend(int day, int aCount, Player *p);

#endif
