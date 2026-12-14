//In ra trạng thái hiện tại
void showStatus(int day, int weekday, int money, int health, int energy,
    int knowledge, int social, int progress, int attended){
    if (weekday != 8){
        printf("\n========== DAY %02d / 30 | THU %d ==========\n", day, weekday);
    }
    else {
        printf("\n========== DAY %02d / 30 | CHU NHAT ==========\n", day);
    }
    printf("Money = %d nghin | Health = %d | Energy = %d | Knowledge = %d | Social = %d\n",
        money, health, energy, knowledge, social);
    printf("Progress = %d%% | Hoc = %d/22\n", progress, attended);
}
// Kiểm tra có attend buổi học hay không
void attend(int *energy, int *knowledge, int *attended)
{
    *energy = clamp(*energy - 12);
    *knowledge = clamp(*knowledge + 3);
    (*attended)++;
}
// Hàm thực hiện các hành động trong ngày
int action(int day, int *money, int *health, int *energy, int *knowledge,
    int *social, int *progress, int *worked, int *earned, int *spent)
{
    int choice, ok;
    do {
        printf("\nM=%d H=%d E=%d K=%d S=%d P=%d\n",
            *money, *health, *energy, *knowledge, *social, *progress);
        printf("\n1.On PRF  2.Code AS  3.Hoc nhom  4.Lam them\n");
        printf("5.Nghi Dom  6.Di bo  7.Vovinam  8.CLB\n");
        printf("9.Hen ban  10.Tro chuyen  11.Giai tri\n");
        printf("Chon hoat dong: ");
        choice = readNumber(1, 11);
        if (choice <= 3) {
            ok = study(choice, day, energy, knowledge, progress);
        } else if (choice == 4) {
            ok = work(money, energy, worked, earned);
        } else if (choice <= 7) {
            ok = recovery(choice, health, energy, social);
        } else {
            ok = socialAction(choice, money, energy, social, spent);
        }
        if (!ok) printf("Khong du dieu kien. Chon lai, khong mat luot.\n");
    } while (!ok);
    return 1;
}
