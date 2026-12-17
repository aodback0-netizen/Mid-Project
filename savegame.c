/* savegame.c - Quan ly luu va tai trang thai choi (New Game / Load Game)
   duoi dang file nhi phan (savegame.bin). */
#include <stdio.h>
#include "savegame.h"

/* Kiem tra file save co ton tai va hop le hay khong (1 = hop le, 0 = khong). */
int saveExists(const char *filename)
{
    SaveData tmp;
    return loadGame(filename, &tmp);
}

/* Ghi trang thai game hien tai xuong file nhi phan. Tra ve 1 neu thanh cong. */
int saveGame(const char *filename, const SaveData *data)
{
    FILE *fp;
    SaveData out;

    if (filename == NULL || data == NULL) {
        return 0;
    }
    out = *data;
    out.magic = SAVE_GAME_MAGIC;
    out.version = SAVE_GAME_VERSION;

    fp = fopen(filename, "wb");
    if (fp == NULL) {
        return 0;
    }
    if (fwrite(&out, sizeof(SaveData), 1, fp) != 1) {
        fclose(fp);
        return 0;
    }
    fclose(fp);
    return 1;
}

/* Doc trang thai game tu file nhi phan. Tra ve 1 neu hop le, 0 neu khong co/loi. */
int loadGame(const char *filename, SaveData *data)
{
    FILE *fp;
    SaveData tmp;

    if (filename == NULL || data == NULL) {
        return 0;
    }
    fp = fopen(filename, "rb");
    if (fp == NULL) {
        return 0;
    }
    if (fread(&tmp, sizeof(SaveData), 1, fp) != 1) {
        fclose(fp);
        return 0;
    }
    fclose(fp);

    if (tmp.magic != SAVE_GAME_MAGIC || tmp.version != SAVE_GAME_VERSION) {
        return 0;
    }
    if (tmp.day < 1 || tmp.day > 30 || tmp.slot < 0 || tmp.slot > 2) {
        return 0;
    }
    *data = tmp;
    return 1;
}

/* Xoa file save khi van choi da ket thuc hoac tao New Game moi. */
void deleteSaveGame(const char *filename)
{
    if (filename != NULL) {
        remove(filename);
    }
}

/* Hien thi tom tat file save cho nguoi choi xem truoc khi chon Load Game. */
void printSaveSummary(const SaveData *data)
{
    if (data == NULL) {
        return;
    }
    printf("  [File save: Ngay %d/30 | Khung %d | M=%d H=%d E=%d K=%d S=%d P=%d]\n",
        data->day,
        data->slot == 0 ? 1 : data->slot,
        data->player.money,
        data->player.health,
        data->player.energy,
        data->player.knowledge,
        data->player.social,
        data->player.progress);
}
