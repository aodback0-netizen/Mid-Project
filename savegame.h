#ifndef SAVEGAME_H
#define SAVEGAME_H

#include "functCall.h"

#define SAVE_GAME_FILE "savegame.bin"
#define SAVE_GAME_MAGIC 0x484F4C41u /* "HOLA" */
#define SAVE_GAME_VERSION 1

typedef struct {
    unsigned int magic;
    int version;
    Player player;
    unsigned int seed;
    int day;
    int weekStart;
    int relationship; /* 1 = Doc than/crush, 2 = Co nguoi yeu */
    int slot;         /* 0 = dau ngay, 1 = khung 1/2, 2 = khung 2/2 */
    int roll;         /* roll su kien trong ngay */
} SaveData;

int saveExists(const char *filename);
int saveGame(const char *filename, const SaveData *data);
int loadGame(const char *filename, SaveData *data);
void deleteSaveGame(const char *filename);
void printSaveSummary(const SaveData *data);

#endif
