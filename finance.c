/* finance.c - Module Tai chinh: pay, earn, bill, work.
   Moi thay doi tien deu di qua pay()/earn(), nen luon dung:
   money = 3000 + earned - spent. */

#define BILL_COST 100   //hóa đơn ngày 14 và 28 (nghìn đồng)
#define WORK_PAY 120    //tiền mỗi lần làm thêm (nghìn đồng)
#define WORK_ENERGY 28  //năng lượng mất mỗi lần làm thêm

// Trừ tiền nếu đủ. Trả về 1 nếu trả được, 0 nếu không đủ (khi đó không trừ gì).
int pay(int *money, int *spent, int price)
{
    if (price < 0 || *money < price) {
        return 0;
    }
    *money = *money - price;
    *spent = *spent + price;
    return 1;
}

// Cộng tiền kiếm được. Bỏ qua số âm để không ai dùng earn() để trừ tiền.
void earn(int *money, int *earned, int amount)
{
    if (amount <= 0) {
        return;
    }
    *money = *money + amount;
    *earned = *earned + amount;
}

// Ngày 14 và 28 phải trả hóa đơn. Trả về 0 nếu không đủ tiền (main sẽ cho thua).
int bill(int day, int *money, int *spent)
{
    if (day != 14 && day != 28) {
        return 1;
    }
    printf("Hoa don dien nuoc ngay %d: %d nghin.\n", day, BILL_COST);
    if (!pay(money, spent, BILL_COST)) {
        printf("Khong du tien tra hoa don!\n");
        return 0;
    }
    printf("Da tra hoa don, con %d nghin.\n", *money);
    return 1;
}

// Làm thêm: tối đa 1 lần/ngày và phải đủ năng lượng.
// Trả về 0 nếu không làm được (in rõ lý do), 1 nếu làm được.
int work(int *money, int *energy, int *worked, int *earned)
{
    if (*worked) {
        printf("Hom nay da lam them roi.\n");
        return 0;
    }
    if (*energy <= WORK_ENERGY) {   /* lam xong ma E = 0 la thua */
        printf("Can hon %d nang luong de lam them (dang co %d).\n",
            WORK_ENERGY, *energy);
        return 0;
    }
    *energy = *energy - WORK_ENERGY;
    earn(money, earned, WORK_PAY);
    *worked = 1;
    printf("Lam them: +%d nghin, E -%d.\n", WORK_PAY, WORK_ENERGY);
    return 1;
}
