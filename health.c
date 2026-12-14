/* health.c - Module Suc khoe & Nang luong: meal.
   (recovery va endDay se viet tiep vao file nay.) */

#define CHEAPEST_MEAL 40  //giá gói ăn rẻ nhất (nghìn đồng)

// Bữa ăn mỗi ngày: chọn 1 trong 3 gói (plan mục 2.1).
// Trả về 0 nếu không đủ tiền cho gói rẻ nhất (main sẽ cho thua), 1 nếu đã ăn.
int meal(int *money, int *health, int *energy, int *spent)
{
    int choice, price, dh, de, paid;

    if (*money < CHEAPEST_MEAL) {
        printf("Khong du %d nghin cho bua an re nhat!\n", CHEAPEST_MEAL);
        return 0;
    }
    printf("Goi an: 1.40k (H-2)  2.60k (H+2 E+5)  3.85k (H+3 E+10): ");
    do {
        choice = readNumber(1, 3);
        switch (choice) {
            case 1:
                price = CHEAPEST_MEAL; dh = -2; de = 0;
                break;
            case 2:
                price = 60; dh = 2; de = 5;
                break;
            default:
                price = 85; dh = 3; de = 10;
                break;
        }
        paid = pay(money, spent, price);
        if (!paid) {
            printf("Khong du tien cho goi %dk. Chon goi khac: ", price);
        }
    } while (!paid);

    *health = clamp(*health + dh);
    *energy = clamp(*energy + de);
    printf("Da an goi %dk: H%+d E%+d, con %d nghin.\n", price, dh, de, *money);
    return 1;
}
