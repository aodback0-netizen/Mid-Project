#ifndef EVENT_H
#define EVENT_H

#include "functCall.h"

#define EVENTS_BIN_FILE "events.bin"
#define EVENTS_BIN_MAGIC 0x45564E54u /* "EVNT" */
#define EVENTS_BIN_VERSION 1
#define MAX_BINARY_EVENTS 64
#define MAX_EVENT_OPTIONS 3
#define EVENT_TITLE_LEN 128
#define EVENT_OPT_LEN 64

typedef enum {
    EVT_BASIC_BIG = 0,
    EVT_BASIC_NORMAL = 1,
    EVT_HOALAC_NORMAL = 2,
    EVT_HOALAC_BIG = 3
} EventCategory;

typedef struct {
    unsigned int magic;
    int version;
    int count;
} EventFileHeader;

typedef struct {
    int id;
    int category;
    int numOptions;
    int showDay;
    char title[EVENT_TITLE_LEN];
    char options[MAX_EVENT_OPTIONS][EVENT_OPT_LEN];
    int effects[MAX_EVENT_OPTIONS][6]; /* M H E K S P */
} EventData;

/* Ham noi vong lap ngay voi su kien (dinh nghia trong main.c) */
int dailyEvent(int day, int roll, Player *p);

/* Dinh nghia trong events.c */
int eventBasic(int day, int roll, Player *p);

/* Dinh nghia trong events_bin.c */
int writeEventsBinary(const char *filename, const EventData *events, int count);
int convertEventsToBinary(const char *filename);
int loadEventsBinary(const char *filename, EventData *events, int maxCount);
int ensureEventsBinary(const char *filename, EventData *events, int maxCount);
int runEventBinary(const EventData *ev, int day, Player *p);
int dailyEventBinary(int day, int roll, Player *p, const EventData *events, int eventCount);

#endif
