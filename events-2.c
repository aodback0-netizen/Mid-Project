/* events_hoalac.c - su kien Hoa Lac. Cot so: M H E K S P.
   Can resolveEvent() (nguyen mau trong functCall.h). */

/* ===== LOAI 1: A ton tien de hoi 1 chi so ===== */
int eventMatDien(int day, int *money, int *health, int *energy, int *knowledge,
    int *social, int *progress, int *spent)
{
    printf("\n[Ngay %d] Dom mat dien giua trua nong!\n", day);
    printf("1. Ra quan co dieu hoa (M -60, E +12)\n");
    printf("2. Ngoi hanh lang tam chuyen (H -5, S +8)\n");
    return resolveEvent(day, money, health, energy, knowledge,
        social, progress, spent,
        -60, 0, 12, 0, 0, 0,  /* A: M H E K S P */
        0, -5, 0, 0, 8, 0); /* B: M H E K S P */
}

int eventTroiNom(int day, int *money, int *health, int *energy, int *knowledge,
    int *social, int *progress, int *spent)
{
    printf("\n[Ngay %d] Troi nom, quan ao phoi mai khong kho!\n", day);
    printf("1. Mang ra tiem say (M -40, H +8)\n");
    printf("2. Mac tam do am, do ton suc (H -6, E +4)\n");
    return resolveEvent(day, money, health, energy, knowledge,
        social, progress, spent,
        -40, 8, 0, 0, 0, 0,  /* A: M H E K S P */
        0, -6, 4, 0, 0, 0); /* B: M H E K S P */
}

int eventSinhNhat(int day, int *money, int *health, int *energy, int *knowledge,
    int *social, int *progress, int *spent)
{
    printf("\n[Ngay %d] Toi nay sinh nhat ban cung Dom!\n", day);
    printf("1. Gop tien mua banh (M -70, S +10)\n");
    printf("2. Kieu ban on bai (K +3, S -5)\n");
    return resolveEvent(day, money, health, energy, knowledge,
        social, progress, spent,
        -70, 0, 0, 0, 10, 0,  /* A: M H E K S P */
        0, 0, 0, 3, -5, 0); /* B: M H E K S P */
}


/* ===== LOAI 2: doi chi so nay lay chi so khac (khong ton tien) ===== */
int eventDanBo(int day, int *money, int *health, int *energy, int *knowledge,
    int *social, int *progress, int *spent)
{
    printf("\n[Ngay %d] Dan bo Hoa Lac dung chan giua duong!\n", day);
    printf("1. Di duong vong (H +5, E -8)\n");
    printf("2. Dung quay clip gui nhom (S +8, P -3)\n");
    return resolveEvent(day, money, health, energy, knowledge,
        social, progress, spent,
        0, 5, -8, 0, 0, 0,  /* A: M H E K S P */
        0, 0, 0, 0, 8, -3); /* B: M H E K S P */
}

int eventSapWifi(int day, int *money, int *health, int *energy, int *knowledge,
    int *social, int *progress, int *spent)
{
    printf("\n[Ngay %d] Wifi Dom sap dung luc can!\n", day);
    printf("1. Om laptop ra thu vien (E -8, P +6)\n");
    printf("2. Ru ca phong choi ma soi (K -3, S +10)\n");
    return resolveEvent(day, money, health, energy, knowledge,
        social, progress, spent,
        0, 0, -8, 0, 0, 6,  /* A: M H E K S P */
        0, 0, 0, -3, 10, 0); /* B: M H E K S P */
}

int eventMeGoi(int day, int *money, int *health, int *energy, int *knowledge,
    int *social, int *progress, int *spent)
{
    printf("\n[Ngay %d] Me goi video luc ban dang code!\n", day);
    printf("1. Noi chuyen voi me ca tieng (E +10, P -4)\n");
    printf("2. Xin me goi sau (S -5, P +6)\n");
    return resolveEvent(day, money, health, energy, knowledge,
        social, progress, spent,
        0, 0, 10, 0, 0, -4,  /* A: M H E K S P */
        0, 0, 0, 0, -5, 6); /* B: M H E K S P */
}


/* ===== LOAI 3: mat nhieu de duoc nhieu ===== */
int eventHackathon(int day, int *money, int *health, int *energy, int *knowledge,
    int *social, int *progress, int *spent)
{
    printf("\n[Ngay %d] CLB ru thi hackathon xuyen dem!\n", day);
    printf("1. Thuc trang cung team (H -10, E -20, K +4, S +6, P +8)\n");
    printf("2. O nha ngu som (H +8, E +12, S -6, P -3)\n");
    return resolveEvent(day, money, health, energy, knowledge,
        social, progress, spent,
        0, -10, -20, 4, 6, 8,  /* A: M H E K S P */
        0, 8, 12, 0, -6, -3); /* B: M H E K S P */
}

int eventDemNhac(int day, int *money, int *health, int *energy, int *knowledge,
    int *social, int *progress, int *spent)
{
    printf("\n[Ngay %d] Dem nhac o truong, crush/nguoi thuong cung di!\n", day);
    printf("1. Mua ve di quay (M -50, H -5, E +10, S +10, P -5)\n");
    printf("2. O phong on bai mot minh (E -10, K +4, S -6, P +6)\n");
    return resolveEvent(day, money, health, energy, knowledge,
        social, progress, spent,
        -50, -5, 10, 0, 10, -5,  /* A: M H E K S P */
        0, 0, -10, 4, -6, 6); /* B: M H E K S P */
}

int eventChayHo(int day, int *money, int *health, int *energy, int *knowledge,
    int *social, int *progress, int *spent)
{
    printf("\n[Ngay %d] Lop to chuc chay bo quanh ho luc 5h sang!\n", day);
    printf("1. Day chay cung lop (H +10, E -18, S +6, P -4)\n");
    printf("2. Trum chan, mo may lam bai (H -6, E +8, S -4, P +5)\n");
    return resolveEvent(day, money, health, energy, knowledge,
        social, progress, spent,
        0, 10, -18, 0, 6, -4,  /* A: M H E K S P */
        0, -6, 8, 0, -4, 5); /* B: M H E K S P */
}

/* ===== THEM: su kien thuong (loai 1, 2, 3) ===== */
int eventMuoi(int day, int *money, int *health, int *energy, int *knowledge,
    int *social, int *progress, int *spent)
{
    printf("\n[Ngay %d] Muoi Dom tan cong ca dem!\n", day);
    printf("1. Mua vot muoi (M -50, H +6)\n");
    printf("2. Thuc duoi muoi, tien the on bai (E -8, K +3)\n");
    return resolveEvent(day, money, health, energy, knowledge,
        social, progress, spent,
        -50, 6, 0, 0, 0, 0,  /* A: M H E K S P */
        0, 0, -8, 3, 0, 0); /* B: M H E K S P */
}

int eventMuaNgap(int day, int *money, int *health, int *energy, int *knowledge,
    int *social, int *progress, int *spent)
{
    printf("\n[Ngay %d] Mua ngap duong den giang duong!\n", day);
    printf("1. Goi xe cho do met (M -30, E +8)\n");
    printf("2. Loi bo cung dam ban (H -6, S +7)\n");
    return resolveEvent(day, money, health, energy, knowledge,
        social, progress, spent,
        -30, 0, 8, 0, 0, 0,  /* A: M H E K S P */
        0, -6, 0, 0, 7, 0); /* B: M H E K S P */
}

int eventKaraoke(int day, int *money, int *health, int *energy, int *knowledge,
    int *social, int *progress, int *spent)
{
    printf("\n[Ngay %d] Phong ben mo karaoke am i!\n", day);
    printf("1. Sang hat cung cho vui (E -6, S +8)\n");
    printf("2. Deo tai nghe, ngoi on bai (K +3, S -4)\n");
    return resolveEvent(day, money, health, energy, knowledge,
        social, progress, spent,
        0, 0, -6, 0, 8, 0,  /* A: M H E K S P */
        0, 0, 0, 3, -4, 0); /* B: M H E K S P */
}

int eventMeoDom(int day, int *money, int *health, int *energy, int *knowledge,
    int *social, int *progress, int *spent)
{
    printf("\n[Ngay %d] Meo hoang chui vao phong ban!\n", day);
    printf("1. Choi voi meo (E +8, P -3)\n");
    printf("2. Be meo ra ngoai, lam bai (E -6, P +5)\n");
    return resolveEvent(day, money, health, energy, knowledge,
        social, progress, spent,
        0, 0, 8, 0, 0, -3,  /* A: M H E K S P */
        0, 0, -6, 0, 0, 5); /* B: M H E K S P */
}

int eventTinhNguyen(int day, int *money, int *health, int *energy, int *knowledge,
    int *social, int *progress, int *spent)
{
    printf("\n[Ngay %d] CLB can nguoi lam tinh nguyen ca ngay!\n", day);
    printf("1. Xung phong di (H -4, E -15, K +2, S +10)\n");
    printf("2. Tu choi, o phong nghi (E +10, S -6, P -3)\n");
    return resolveEvent(day, money, health, energy, knowledge,
        social, progress, spent,
        0, -4, -15, 2, 10, 0,  /* A: M H E K S P */
        0, 0, 10, 0, -6, -3); /* B: M H E K S P */
}

/* ===== SU KIEN LON: phat nang hoac thuong khong mat gi ===== */
int bigSotCao(int day, int *money, int *health, int *energy, int *knowledge,
    int *social, int *progress, int *spent)
{
    printf("\n=== SU KIEN LON ===\n[Ngay %d] Nua dem ban sot cao!\n", day);
    printf("1. Di vien kham (M -80, E -10, P -4)\n");
    printf("2. Tu nam chiu o Dom (H -15, E -15)\n");
    return resolveEvent(day, money, health, energy, knowledge,
        social, progress, spent,
        -80, 0, -10, 0, 0, -4,  /* A: M H E K S P */
        0, -15, -15, 0, 0, 0); /* B: M H E K S P */
}

int bigHoanDeadline(int day, int *money, int *health, int *energy, int *knowledge,
    int *social, int *progress, int *spent)
{
    printf("\n=== SU KIEN LON ===\n[Ngay %d] Thay bao hoan deadline ca tuan!\n", day);
    printf("1. Tranh thu lam truoc bai (P +8)\n");
    printf("2. Ngu bu cho da (H +10, E +18)\n");
    return resolveEvent(day, money, health, energy, knowledge,
        social, progress, spent,
        0, 0, 0, 0, 0, 8,  /* A: M H E K S P */
        0, 10, 18, 0, 0, 0); /* B: M H E K S P */
}

int bigMatCode(int day, int *money, int *health, int *energy, int *knowledge,
    int *social, int *progress, int *spent)
{
    printf("\n=== SU KIEN LON ===\n[Ngay %d] O cung hong, mat sach code assignment!\n", day);
    printf("1. Mang di cuu du lieu (M -80, E -8, P -4)\n");
    printf("2. Thuc dem code lai tu dau (H -10, E -20, K +3, P -10)\n");
    return resolveEvent(day, money, health, energy, knowledge,
        social, progress, spent,
        -80, 0, -8, 0, 0, -4,  /* A: M H E K S P */
        0, -10, -20, 3, 0, -10); /* B: M H E K S P */
}

int bigVoDich(int day, int *money, int *health, int *energy, int *knowledge,
    int *social, int *progress, int *spent)
{
    printf("\n=== SU KIEN LON ===\n[Ngay %d] Doi cua Dom ban vo dich giai truong!\n", day);
    printf("1. An mung cung ca doi (E +8, S +10)\n");
    printf("2. Ve ngu mot giac that ngon (H +12, E +15)\n");
    return resolveEvent(day, money, health, energy, knowledge,
        social, progress, spent,
        0, 0, 8, 0, 10, 0,  /* A: M H E K S P */
        0, 12, 15, 0, 0, 0); /* B: M H E K S P */
}

int bigCaiNhau(int day, int *money, int *health, int *energy, int *knowledge,
    int *social, int *progress, int *spent)
{
    printf("\n=== SU KIEN LON ===\n[Ngay %d] Cai nhau to voi crush/nguoi thuong!\n", day);
    printf("1. Hen ra quan noi chuyen (M -60, E -12, S -5)\n");
    printf("2. Im lang, mac ke (H -8, S -18, P -5)\n");
    return resolveEvent(day, money, health, energy, knowledge,
        social, progress, spent,
        -60, 0, -12, 0, -5, 0,  /* A: M H E K S P */
        0, -8, 0, 0, -18, -5); /* B: M H E K S P */
}

int bigTaiLieu(int day, int *money, int *health, int *energy, int *knowledge,
    int *social, int *progress, int *spent)
{
    printf("\n=== SU KIEN LON ===\n[Ngay %d] Anh chi khoa tren tang bo tai lieu xin!\n", day);
    printf("1. Tu minh nghien ngam (K +4, P +6)\n");
    printf("2. Chia se cho ca nhom (K +2, S +10, P +3)\n");
    return resolveEvent(day, money, health, energy, knowledge,
        social, progress, spent,
        0, 0, 0, 4, 0, 6,  /* A: M H E K S P */
        0, 0, 0, 2, 10, 3); /* B: M H E K S P */
}

/* Ngay 5, 10, 15, 20, 25, 30: su kien lon (moi cai 1 lan).
   Ngay khac: su kien thuong, 2 ngay lien nhau khong trung. */
int eventHoaLac(int day, int roll, int *money, int *health, int *energy,
    int *knowledge, int *social, int *progress, int *spent)
{
    if (day % 5 == 0) {
        switch (day / 5 - 1) {
        case 0:
            return bigSotCao(day, money, health, energy,
                knowledge, social, progress, spent);
        case 1:
            return bigHoanDeadline(day, money, health, energy,
                knowledge, social, progress, spent);
        case 2:
            return bigMatCode(day, money, health, energy,
                knowledge, social, progress, spent);
        case 3:
            return bigVoDich(day, money, health, energy,
                knowledge, social, progress, spent);
        case 4:
            return bigCaiNhau(day, money, health, energy,
                knowledge, social, progress, spent);
        default:
            return bigTaiLieu(day, money, health, energy,
                knowledge, social, progress, spent);
        }
    } else {
        switch ((day * 3 + roll) % 14) {
        case 0:
            return eventMatDien(day, money, health, energy,
                knowledge, social, progress, spent);
        case 1:
            return eventTroiNom(day, money, health, energy,
                knowledge, social, progress, spent);
        case 2:
            return eventSinhNhat(day, money, health, energy,
                knowledge, social, progress, spent);
        case 3:
            return eventDanBo(day, money, health, energy,
                knowledge, social, progress, spent);
        case 4:
            return eventSapWifi(day, money, health, energy,
                knowledge, social, progress, spent);
        case 5:
            return eventMeGoi(day, money, health, energy,
                knowledge, social, progress, spent);
        case 6:
            return eventHackathon(day, money, health, energy,
                knowledge, social, progress, spent);
        case 7:
            return eventDemNhac(day, money, health, energy,
                knowledge, social, progress, spent);
        case 8:
            return eventChayHo(day, money, health, energy,
                knowledge, social, progress, spent);
        case 9:
            return eventMuoi(day, money, health, energy,
                knowledge, social, progress, spent);
        case 10:
            return eventMuaNgap(day, money, health, energy,
                knowledge, social, progress, spent);
        case 11:
            return eventKaraoke(day, money, health, energy,
                knowledge, social, progress, spent);
        case 12:
            return eventMeoDom(day, money, health, energy,
                knowledge, social, progress, spent);
        default:
            return eventTinhNguyen(day, money, health, energy,
                knowledge, social, progress, spent);
        }
    }
}
