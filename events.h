#ifndef EVENT_H
#define EVENT_H

/* Ham noi vong lap ngay voi su kien (dinh nghia trong main.c) */
int dailyEvent(int day, int roll, int *money, int *health, int *energy,
    int *knowledge, int *social, int *progress, int *spent);

/* Dinh nghia trong events.c */
int eventBasic(int day, int roll, int *money, int *health, int *energy,
    int *knowledge, int *social, int *progress, int *spent);

#endif
