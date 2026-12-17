#ifndef EVENT_H
#define EVENT_H

/* Ham noi vong lap ngay voi su kien (dinh nghia trong main.c) */
int dailyEvent(int day, int roll, Player *p);

/* Dinh nghia trong events.c */
int eventBasic(int day, int roll, Player *p);

#endif
