/* resolve_tam.c - BAN TAM de chay thu. Xoa khi nhom co resolveEvent that. */
int resolveEvent(int day, int *money, int *health, int *energy,
    int *knowledge, int *social, int *progress, int *spent,
    int am, int ah, int ae, int ak, int as, int ap,
    int bm, int bh, int be, int bk, int bs, int bp)
{
    int choice;

    (void)day;
    (void)bm; /* lua chon 2 khong ton tien */
    printf("Chon 1 hoac 2: ");
    choice = readNumber(1, 2);
    if (choice == 1 && am < 0 && !pay(money, spent, -am)) {
        printf("Khong du tien, chuyen sang phuong an 2.\n");
        choice = 2;
    }
    *health = clamp(*health + (choice == 1 ? ah : bh));
    *energy = clamp(*energy + (choice == 1 ? ae : be));
    *knowledge = clamp(*knowledge + (choice == 1 ? ak : bk));
    *social = clamp(*social + (choice == 1 ? as : bs));
    *progress = clamp(*progress + (choice == 1 ? ap : bp));
    return choice;
}
