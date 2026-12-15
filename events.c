#include <stdio.h>
#include <stdlib.h>
#include "functCall.h"
#include "events.h"
#include "events-ending-resolve.c"

int dailyEvent(int day, int roll, int *money, int *health, int *energy,  int *knowledge, int *social, int *progress, int *spent) {
	int eventType;
	int eventID;
	int choice;

	(void)roll;

	// Chon loai Event
	eventType = rand() % 100;

	if (eventType < 20) {
		eventID = rand() % 6 + 1;

		printf("\n========== EVENT BIG ==========\n");

		switch (eventID) {

			case 1:
				printf("\n[Ngay %d] LAPTOP CUA BAN BAT NGO BI HONG!\n", day);
				printf("1. Mang di sua - Money -150, Progress +5\n");
				printf("2. Nho ban giup - Social +5, Progress +2\n");

				choice = readNumber(1, 2);

				if (choice == 1 && *money >= 150) {
					*money -= 150;
					*spent += 150;
					*progress += 5;
				} else {
					if (choice == 1) {
						printf("Khong du tien, chuyen sang phuong an 2.\n");
						choice = 2;
					}
					*social += 5;
					*progress += 2;
				}
				break;


			case 2:
				printf("\n[Ngay %d] HAN NOP ASSIGNMENT DANG DEN GAN!\n", day);
				printf("1. Thuc hien ngay - Progress +20, Energy -12\n");
				printf("2. Lam cung nhom - Progress +12, Social +5\n");

				choice = readNumber(1, 2);

				if (choice == 1) {
					*progress += 20;
					*energy -= 12;
				} else {
					*progress += 12;
					*social += 5;
				}
				break;

			case 3:
				printf("\n[Ngay %d] BAN CAM THAY KHONG KHOE!\n", day);
				printf("1. Di kham - Money -100, Health +15\n");
				printf("2. Nghi ngoi - Energy +8, Health +5, Progress -5\n");

				choice = readNumber(1, 2);

				if (choice == 1 && *money >= 100) {
					*money -= 100;
					*spent += 100;
					*health += 15;
				} else {
					if (choice == 1) {
						printf("Khong du tien, chuyen sang phuong an 2.\n");
						choice = 2;
					}
					*energy += 8;
					*progress -= 5;
					*health += 5;
				}
				break;

			case 4:
				printf("\n[Ngay %d] Ban nhan duoc mot cong viec tot!\n", day);
				printf("1. Nhan viec - Money +200, Energy -15\n");
				printf("2. Tu choi - Knowledge +5, Energy +3\n");

				choice = readNumber(1, 2);

				if (choice == 1) {
					*money += 200;
					*energy -= 15;
				} else {
					*knowledge += 5;
					*energy += 3;
				}
				break;

			case 5:
				printf("\n[Ngay %d] Ban co co hoi nhan hoc bong!\n", day);
				printf("1. Tap trung on tap - Knowledge +10, Energy -10\n");
				printf("2. Nho ban hoc cung - Knowledge +6, Social +5\n");

				choice = readNumber(1, 2);

				if (choice == 1) {
					*knowledge += 10;
					*energy -= 10;
				} else {
					*knowledge += 6;
					*social += 5;
				}
				break;

			case 6:
				printf("\n[Ngay %d] Lop ban to chuc mot su kien lon!\n", day);
				printf("1. Tham gia - Social +10, Energy -8\n");
				printf("2. O lai hoc - Knowledge +6, Progress +5\n");

				choice = readNumber(1, 2);

				if (choice == 1) {
					*social += 10;
					*energy -= 8;
				} else {
					*knowledge += 6;
					*progress += 5;
				}
				break;
		}
	} else {
		eventID = rand() % 15 + 1;

		printf("\n========== NORMAL EVENT ==========\n");

		switch (eventID) {
			case 1:
				printf("Ban tim duoc mot bua an gia re.\n");
				printf("1. Mua bua an (-100 M, +5 H)\n");
				printf("2. Tu nau an (+5 E)\n");
				choice = readNumber(1, 2);

				if (choice == 1) {
					if (*money >= 100) {
						*money -= 100;
						*spent += 100;
						*health = clamp(*health + 5);
					} else {
						printf("Khong du tien. Chon phuong an 2.\n");
						choice = 2;
						*energy = clamp(*energy + 5);
					}
				} else {
					*energy = clamp(*energy + 5);
				}
				break;

			case 2:
				printf("Ban co thoi gian den thu vien.\n");
				printf("1. Doc sach (+8 K)\n");
				printf("2. Nghi ngoi (+5 H)\n");
				choice = readNumber(1, 2);

				if (choice == 1)
					*knowledge = clamp(*knowledge + 8);
				else
					*health = clamp(*health + 5);
				break;

			case 3:
				printf("Ban cung phong can ban giup do.\n");
				printf("1. Giup ban (+8 S, -5 E)\n");
				printf("2. Tu choi (+5 E)\n");
				choice = readNumber(1, 2);

				if (choice == 1) {
					*social = clamp(*social + 8);
					*energy = clamp(*energy - 5);
				} else
					*energy = clamp(*energy + 5);
				break;

			case 4:
				printf("Ban co co hoi lam them.\n");
				printf("1. Lam them (+200 M, -8 E)\n");
				printf("2. Tu choi (+5 H)\n");
				choice = readNumber(1, 2);

				if (choice == 1) {
					*money += 200;
					*energy = clamp(*energy - 8);
				} else
					*health = clamp(*health + 5);
				break;

			case 5:
				printf("Ban lam that lac tai lieu hoc tap.\n");
				printf("1. Tim lai (+5 K, -5 E)\n");
				printf("2. Mua tai lieu moi (-100 M, +5 K)\n");
				choice = readNumber(1, 2);

				if (choice == 1) {
					*knowledge = clamp(*knowledge + 5);
					*energy = clamp(*energy - 5);
				} else if (*money >= 100) {
					*money -= 100;
					*spent += 100;
					*knowledge = clamp(*knowledge + 5);
				} else {
					printf("Khong du tien, chon phuong an 1.\n");
					choice = 1;
					*knowledge = clamp(*knowledge + 5);
					*energy = clamp(*energy - 5);
				}
				break;

			case 6:
				printf("Ban be ru ban tham gia tro choi nho.\n");
				printf("1. Tham gia (+8 S, -5 E)\n");
				printf("2. Tu choi (+5 K)\n");
				choice = readNumber(1, 2);

				if (choice == 1) {
					*social = clamp(*social + 8);
					*energy = clamp(*energy - 5);
				} else
					*knowledge = clamp(*knowledge + 5);
				break;

			case 7:
				printf("Xe cua ban gap truc trac.\n");
				printf("1. Sua xe (-100 M, +5 E)\n");
				printf("2. Di bo (-8 E, +3 H)\n");
				choice = readNumber(1, 2);

				if (choice == 1 && *money >= 100) {
					*money -= 100;
					*spent += 100;
					*energy = clamp(*energy + 5);
				} else {
					if (choice == 1) {
						printf("Khong du tien, chuyen sang di bo.\n");
						choice = 2;
					}
					*energy = clamp(*energy - 8);
					*health = clamp(*health + 3);
				}
				break;

			case 8:
				printf("Ban bat ngo co mot bai kiem tra nho.\n");
				printf("1. On tap (+8 K, -5 E)\n");
				printf("2. Bo qua (+3 S)\n");
				choice = readNumber(1, 2);

				if (choice == 1) {
					*knowledge = clamp(*knowledge + 8);
					*energy = clamp(*energy - 5);
				} else
					*social = clamp(*social + 3);
				break;

			case 9:
				printf("Ban ngu quen va suyt tre hoc.\n");
				printf("1. Chay den lop (-8 E, +3 K)\n");
				printf("2. Nghi ngoi (+5 H)\n");
				choice = readNumber(1, 2);

				if (choice == 1) {
					*energy = clamp(*energy - 8);
					*knowledge = clamp(*knowledge + 3);
				} else
					*health = clamp(*health + 5);
				break;

			case 10:
				printf("Ban tim duoc tai lieu hoc tap online.\n");
				printf("1. Hoc tai lieu (+8 K, -5 E)\n");
				printf("2. Luu lai de sau (+3 P)\n");
				choice = readNumber(1, 2);

				if (choice == 1) {
					*knowledge = clamp(*knowledge + 8);
					*energy = clamp(*energy - 5);
				} else
					*progress = clamp(*progress + 3);
				break;

			case 11:
				printf("Ban quen duoc mot nguoi ban moi.\n");
				printf("1. Tro chuyen (+8 S)\n");
				printf("2. Tro ve hoc bai (+5 K)\n");
				choice = readNumber(1, 2);

				if (choice == 1)
					*social = clamp(*social + 8);
				else
					*knowledge = clamp(*knowledge + 5);
				break;

			case 12:
				printf("Ban be ru di ca phe.\n");
				printf("1. Di cung (-100 M, +8 S)\n");
				printf("2. Tu choi (+5 K)\n");
				choice = readNumber(1, 2);

				if (choice == 1 && *money >= 100) {
					*money -= 100;
					*spent += 100;
					*social = clamp(*social + 8);
				} else {
					if (choice == 1) {
						printf("Khong du tien, chuyen sang phuong an 2.\n");
						choice = 2;
					}
					*knowledge = clamp(*knowledge + 5);
				}
				break;

			case 13:
				printf("Nhom hoc tap cua ban dang can nguoi ho tro.\n");
				printf("1. Tham gia (+8 K, +5 S, -8 E)\n");
				printf("2. Tu hoc (+5 K)\n");
				choice = readNumber(1, 2);

				if (choice == 1) {
					*knowledge = clamp(*knowledge + 8);
					*social = clamp(*social + 5);
					*energy = clamp(*energy - 8);
				} else
					*knowledge = clamp(*knowledge + 5);
				break;

			case 14:
				printf("Thoi tiet hom nay khong tot.\n");
				printf("1. O trong phong (+5 H)\n");
				printf("2. Van di hoc (+5 K, -8 E)\n");
				choice = readNumber(1, 2);

				if (choice == 1)
					*health = clamp(*health + 5);
				else {
					*knowledge = clamp(*knowledge + 5);
					*energy = clamp(*energy - 8);
				}
				break;

			case 15:
				printf("Phong cua ban qua bo bon.\n");
				printf("1. Don dep (+5 H, -5 E)\n");
				printf("2. Bo qua (+3 S)\n");
				choice = readNumber(1, 2);

				if (choice == 1) {
					*health = clamp(*health + 5);
					*energy = clamp(*energy - 5);
				} else
					*social = clamp(*social + 3);
				break;

			default:
				printf("Khong tim thay su kien.\n");
				return 0;
		}
	}
	*health = clamp(*health);
	*energy = clamp(*energy);
	*knowledge = clamp(*knowledge);
	*social = clamp(*social);
	*progress = clamp(*progress);
	(void)day;

	return choice;
}
