/* stub_tam.c - HAM GIA, chi de main.c bien dich va chay thu khi
   cac ban chua gui ham that. Ham nao co ban that roi thi XOA ham gia
   tuong ung o day (neu khong se bao loi "redefinition of ...").
   Khi khong con ham gia nao: xoa file nay va dong #include "stub_tam.c". */

int pay(int *money, int *spent, int price)
{ printf("[TAM] pay\n"); (void)money; (void)spent; (void)price; return 1; }

void earn(int *money, int *earned, int amount)
{ printf("[TAM] earn\n"); (void)money; (void)earned; (void)amount; }

int bill(int day, int *money, int *spent)
{ (void)day; (void)money; (void)spent; return 1; }

int work(int *money, int *energy, int *worked, int *earned)
{ printf("[TAM] work\n"); (void)money; (void)energy; (void)worked; (void)earned; return 1; }

int meal(int *money, int *health, int *energy, int *spent)
{ printf("[TAM] meal\n"); (void)money; (void)health; (void)energy; (void)spent; return 1; }

int recovery(int choice, int *health, int *energy, int *social)
{ printf("[TAM] recovery %d\n", choice); (void)health; (void)energy; (void)social; return 1; }

void endDay(int *health, int *energy, int *social)
{ (void)health; (void)energy; (void)social; }

int study(int choice, int day, int *energy, int *knowledge, int *progress)
{ printf("[TAM] study %d\n", choice); (void)day; (void)energy; (void)knowledge; (void)progress; return 1; }

int examScore(int knowledge, int energy, int fatigue)
{ (void)knowledge; (void)energy; (void)fatigue; return 0; }

void milestones(int day, int knowledge, int energy, int progress,
    int *ws, int *pt, int *pe, int *submitted)
{ (void)day; (void)knowledge; (void)energy; (void)progress; (void)ws; (void)pt; (void)pe; (void)submitted; }

int socialAction(int choice, int *money, int *energy, int *social, int *spent)
{ printf("[TAM] socialAction %d\n", choice); (void)money; (void)energy; (void)social; (void)spent; return 1; }

int dailyEvent(int day, int roll, int *money, int *health, int *energy,
    int *knowledge, int *social, int *progress, int *spent)
{
    (void)money; (void)health; (void)energy; (void)knowledge; (void)social; (void)progress; (void)spent;
    printf("[TAM] su kien ngay %d, boc so %d. Chon 1 hoac 2: ", day, roll);
    return readNumber(1, 2);
}

void weekend(int day, int aCount, int *health, int *energy,
    int *knowledge, int *social)
{ printf("[TAM] cuoi tuan %d, A=%d\n", day / 7, aCount); (void)health; (void)energy; (void)knowledge; (void)social; }

void ending(int day, int reason, int money, int health, int energy,
    int knowledge, int social, int progress, int attended, int submitted,
    int ws, int pt, int pe, int earned, int spent)
{
    (void)money; (void)health; (void)energy; (void)knowledge; (void)social; (void)progress;
    (void)submitted; (void)ws; (void)pt; (void)pe; (void)earned; (void)spent;
    printf("[TAM] ket thuc: ngay %d, reason %d, di hoc %d/22\n", day, reason, attended);
}
