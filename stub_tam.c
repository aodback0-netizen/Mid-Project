/* stub_tam.c - HAM GIA, chi de main.c bien dich va chay thu khi
   cac ban chua gui ham that. Con lai 6 ham: recovery, endDay, study,
   socialAction, weekend, ending.
   Ham nao co ban that roi thi XOA ham gia tuong ung o day
   (neu khong se bao loi "redefinition of ...").
   Khi khong con ham gia nao: xoa file nay va dong #include "stub_tam.c". */

int recovery(int choice, int *health, int *energy, int *social)
{ printf("[TAM] recovery %d\n", choice); (void)health; (void)energy; (void)social; return 1; }

void endDay(int *health, int *energy, int *social)
{ (void)health; (void)energy; (void)social; }

int study(int choice, int day, int *energy, int *knowledge, int *progress)
{ printf("[TAM] study %d\n", choice); (void)day; (void)energy; (void)knowledge; (void)progress; return 1; }

int socialAction(int choice, int *money, int *energy, int *social, int *spent)
{ printf("[TAM] socialAction %d\n", choice); (void)money; (void)energy; (void)social; (void)spent; return 1; }

void weekend(int day, int aCount, int *health, int *energy,
    int *knowledge, int *social)
{ printf("[TAM] cuoi tuan %d, A=%d\n", day / 7, aCount); (void)health; (void)energy; (void)knowledge; (void)social; }

void ending(int day, int reason, int money, int health, int energy,
    int knowledge, int social, int progress, int attended, int submitted,
    int ws, int pt, int pe, int earned, int spent)
{
    (void)health; (void)energy; (void)knowledge; (void)social; (void)progress;
    (void)submitted; (void)ws; (void)pt; (void)pe;
    printf("[TAM] ket thuc: ngay %d, reason %d, di hoc %d/22\n", day, reason, attended);
    printf("[TAM] tien: 3000 + %d - %d = %d (thuc te %d)\n",
        earned, spent, 3000 + earned - spent, money);
}
