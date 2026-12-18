/* events_bin.c - Luu tru va chay su kien tu file nhi phan (events.bin).
   Chuyen toan bo 41 su kien tu events.c sang mang struct EventData,
   ghi/doc dang nhi phan va cung cap logic chay su kien moi (runEventBinary,
   dailyEventBinary). Can resolve.c duoc include truoc file nay. */
#include <stdio.h>
#include <stdlib.h>
#include "functCall.h"
#include "events.h"

/* Bang du lieu goc dung de xuat ra file nhi phan lan dau (hoac tao lai) */
static const EventData DEFAULT_EVENTS[] = {
    /* ===== EVT_BASIC_BIG (6 su kien, 2 lua chon) ===== */
    {
        1, EVT_BASIC_BIG, 2, 1,
        "LAPTOP CUA BAN BAT NGO BI HONG!",
        {"Mang di sua", "Nho ban giup", ""},
        {{-150, 0, 0, 0, 0, 5}, {0, 0, 0, 0, 5, 2}, {0, 0, 0, 0, 0, 0}}
    },
    {
        2, EVT_BASIC_BIG, 2, 1,
        "HAN NOP ASSIGNMENT DANG DEN GAN!",
        {"Thuc hien ngay", "Lam cung nhom", ""},
        {{0, 0, -12, 0, 0, 20}, {0, 0, 0, 0, 5, 12}, {0, 0, 0, 0, 0, 0}}
    },
    {
        3, EVT_BASIC_BIG, 2, 1,
        "BAN CAM THAY KHONG KHOE!",
        {"Di kham", "Nghi ngoi", ""},
        {{-100, 15, 0, 0, 0, 0}, {0, 5, 8, 0, 0, -5}, {0, 0, 0, 0, 0, 0}}
    },
    {
        4, EVT_BASIC_BIG, 2, 1,
        "Ban nhan duoc mot cong viec tot!",
        {"Nhan viec", "Tu choi", ""},
        {{200, 0, -15, 0, 0, 0}, {0, 0, 3, 5, 0, 0}, {0, 0, 0, 0, 0, 0}}
    },
    {
        5, EVT_BASIC_BIG, 2, 1,
        "Ban co co hoi nhan hoc bong!",
        {"Tap trung on tap", "Nho ban hoc cung", ""},
        {{0, 0, -10, 10, 0, 0}, {0, 0, 0, 6, 5, 0}, {0, 0, 0, 0, 0, 0}}
    },
    {
        6, EVT_BASIC_BIG, 2, 1,
        "Lop ban to chuc mot su kien lon!",
        {"Tham gia", "O lai hoc", ""},
        {{0, 0, -8, 0, 10, 0}, {0, 0, 0, 6, 0, 5}, {0, 0, 0, 0, 0, 0}}
    },

    /* ===== EVT_BASIC_NORMAL (15 su kien, 2 lua chon) ===== */
    {
        1, EVT_BASIC_NORMAL, 2, 0,
        "Ban tim duoc mot bua an gia re.",
        {"Mua bua an", "Tu nau an", ""},
        {{-100, 5, 0, 0, 0, 0}, {0, 0, 5, 0, 0, 0}, {0, 0, 0, 0, 0, 0}}
    },
    {
        2, EVT_BASIC_NORMAL, 2, 0,
        "Ban co thoi gian den thu vien.",
        {"Doc sach", "Nghi ngoi", ""},
        {{0, 0, 0, 8, 0, 0}, {0, 5, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0}}
    },
    {
        3, EVT_BASIC_NORMAL, 2, 0,
        "Ban cung phong can ban giup do.",
        {"Giup ban", "Tu choi", ""},
        {{0, 0, -5, 0, 8, 0}, {0, 0, 5, 0, 0, 0}, {0, 0, 0, 0, 0, 0}}
    },
    {
        4, EVT_BASIC_NORMAL, 2, 0,
        "Ban co co hoi lam them.",
        {"Lam them", "Tu choi", ""},
        {{200, 0, -8, 0, 0, 0}, {0, 5, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0}}
    },
    {
        5, EVT_BASIC_NORMAL, 2, 0,
        "Ban lam that lac tai lieu hoc tap.",
        {"Tim lai", "Mua tai lieu moi", ""},
        {{0, 0, -5, 5, 0, 0}, {-100, 0, 0, 5, 0, 0}, {0, 0, 0, 0, 0, 0}}
    },
    {
        6, EVT_BASIC_NORMAL, 2, 0,
        "Ban be ru ban tham gia tro choi nho.",
        {"Tham gia", "Tu choi", ""},
        {{0, 0, -5, 0, 8, 0}, {0, 0, 0, 5, 0, 0}, {0, 0, 0, 0, 0, 0}}
    },
    {
        7, EVT_BASIC_NORMAL, 2, 0,
        "Xe cua ban gap truc trac.",
        {"Sua xe", "Di bo", ""},
        {{-100, 0, 5, 0, 0, 0}, {0, 3, -8, 0, 0, 0}, {0, 0, 0, 0, 0, 0}}
    },
    {
        8, EVT_BASIC_NORMAL, 2, 0,
        "Ban bat ngo co mot bai kiem tra nho.",
        {"On tap", "Bo qua", ""},
        {{0, 0, -5, 8, 0, 0}, {0, 0, 0, 0, 3, 0}, {0, 0, 0, 0, 0, 0}}
    },
    {
        9, EVT_BASIC_NORMAL, 2, 0,
        "Ban ngu quen va suyt tre hoc.",
        {"Chay den lop", "Nghi ngoi", ""},
        {{0, 0, -8, 3, 0, 0}, {0, 5, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0}}
    },
    {
        10, EVT_BASIC_NORMAL, 2, 0,
        "Ban tim duoc tai lieu hoc tap online.",
        {"Hoc tai lieu", "Luu lai de sau", ""},
        {{0, 0, -5, 8, 0, 0}, {0, 0, 0, 0, 0, 3}, {0, 0, 0, 0, 0, 0}}
    },
    {
        11, EVT_BASIC_NORMAL, 2, 0,
        "Ban quen duoc mot nguoi ban moi.",
        {"Tro chuyen", "Tro ve hoc bai", ""},
        {{0, 0, 0, 0, 8, 0}, {0, 0, 0, 5, 0, 0}, {0, 0, 0, 0, 0, 0}}
    },
    {
        12, EVT_BASIC_NORMAL, 2, 0,
        "Ban be ru di ca phe.",
        {"Di cung", "Tu choi", ""},
        {{-100, 0, 0, 0, 8, 0}, {0, 0, 0, 5, 0, 0}, {0, 0, 0, 0, 0, 0}}
    },
    {
        13, EVT_BASIC_NORMAL, 2, 0,
        "Nhom hoc tap cua ban dang can nguoi ho tro.",
        {"Tham gia", "Tu hoc", ""},
        {{0, 0, -8, 8, 5, 0}, {0, 0, 0, 5, 0, 0}, {0, 0, 0, 0, 0, 0}}
    },
    {
        14, EVT_BASIC_NORMAL, 2, 0,
        "Thoi tiet hom nay khong tot.",
        {"O trong phong", "Van di hoc", ""},
        {{0, 5, 0, 0, 0, 0}, {0, 0, -8, 5, 0, 0}, {0, 0, 0, 0, 0, 0}}
    },
    {
        15, EVT_BASIC_NORMAL, 2, 0,
        "Phong cua ban qua bo bon.",
        {"Don dep", "Bo qua", ""},
        {{0, 5, -5, 0, 0, 0}, {0, 0, 0, 0, 3, 0}, {0, 0, 0, 0, 0, 0}}
    },

    /* ===== EVT_HOALAC_NORMAL (14 su kien, 3 lua chon) ===== */
    {
        0, EVT_HOALAC_NORMAL, 3, 1,
        "Dom mat dien giua trua nong!",
        {"Ra quan co dieu hoa", "Ngoi hanh lang tam chuyen", "Vac laptop di bo ra thu vien"},
        {{-60, 0, 12, 0, 0, 0}, {0, -5, 0, 0, 8, 0}, {0, -6, -10, 3, 0, 6}}
    },
    {
        1, EVT_HOALAC_NORMAL, 3, 1,
        "Troi nom, quan ao mai khong kho!",
        {"Mang ra tiem say", "Muon ban ao mac tam", "Giat lai ca dong, say quat ca toi"},
        {{-40, 8, 0, 0, 0, 0}, {0, 0, 8, 0, -4, 0}, {0, 6, -12, 0, 6, -5}}
    },
    {
        2, EVT_HOALAC_NORMAL, 3, 1,
        "Toi nay sinh nhat ban cung Dom!",
        {"Gop tien mua banh", "Vien co ban on bai", "Thau dem to chuc tiec bat ngo"},
        {{-70, 0, 0, 0, 10, 0}, {0, 0, 0, 3, -5, 0}, {0, -6, -15, 0, 10, 3}}
    },
    {
        3, EVT_HOALAC_NORMAL, 3, 1,
        "Dan bo Hoa Lac dung chan giua duong!",
        {"Goi xe om di duong vong", "Dung quay clip gui nhom", "Lua bo giup bac nong dan"},
        {{-25, 0, 6, 0, 0, 0}, {0, 0, 0, 0, 8, -3}, {0, 8, -12, 2, 6, -4}}
    },
    {
        4, EVT_HOALAC_NORMAL, 3, 1,
        "Wifi Dom sap dung luc can!",
        {"Mua goi 4G", "Ru ca phong choi ma soi", "Tu mo sua router ca buoi"},
        {{-30, 0, 0, 0, 0, 6}, {0, 0, 0, -3, 10, 0}, {0, -4, -10, 4, 8, -3}}
    },
    {
        5, EVT_HOALAC_NORMAL, 3, 1,
        "Me goi video luc ban dang code!",
        {"Dat do an, vua an vua noi chuyen", "Xin me goi sau", "Noi chuyen ca tieng roi code bu"},
        {{-35, 0, 10, 0, 0, 0}, {0, 0, 0, 0, -5, 6}, {0, -8, -12, 0, 8, 5}}
    },
    {
        6, EVT_HOALAC_NORMAL, 3, 1,
        "Muoi Dom tan cong ca dem!",
        {"Mua vot muoi", "Thuc duoi muoi, tien the on bai", "Tong ve sinh ca phong luc nua dem"},
        {{-50, 6, 0, 0, 0, 0}, {0, 0, -8, 3, 0, 0}, {0, 6, -15, 0, 6, -3}}
    },
    {
        7, EVT_HOALAC_NORMAL, 3, 1,
        "Mua ngap duong den giang duong!",
        {"Goi xe cho do met", "Loi bo cung dam ban", "Di vong tim duong kho, vua di vua on"},
        {{-30, 0, 8, 0, 0, 0}, {0, -6, 0, 0, 7, 0}, {0, -4, -12, 4, 3, -2}}
    },
    {
        8, EVT_HOALAC_NORMAL, 3, 1,
        "Phong ben mo karaoke am i!",
        {"Ra quan ca phe ngoi lam bai", "Deo tai nghe, ngoi on bai", "Sang hat toi khuya cung ca tang"},
        {{-45, 0, 0, 0, 0, 7}, {0, 0, 0, 3, -4, 0}, {0, -5, -14, 0, 10, 3}}
    },
    {
        9, EVT_HOALAC_NORMAL, 3, 1,
        "Meo hoang chui vao phong ban!",
        {"Mua pate cho meo an", "Be meo ra ngoai, lam bai", "Nhan nuoi tam, don dep ca buoi"},
        {{-20, 0, 0, 0, 7, 0}, {0, 0, -6, 0, 0, 5}, {0, 5, -12, 0, 8, -5}}
    },
    {
        10, EVT_HOALAC_NORMAL, 3, 1,
        "CLB can nguoi lam tinh nguyen ca ngay!",
        {"Ung ho tien thay vi di", "Tu choi, o phong nghi", "Xung phong di ca ngay"},
        {{-40, 0, 0, 0, 6, 0}, {0, 0, 10, 0, -5, 0}, {0, -4, -15, 2, 10, -3}}
    },
    {
        11, EVT_HOALAC_NORMAL, 3, 1,
        "CLB ru thi hackathon xuyen dem!",
        {"Mua nuoc tang luc, xem co vu", "O nha ngu som", "Thuc trang cung team"},
        {{-30, 0, 8, 0, 0, 0}, {0, 0, 12, 0, -6, 0}, {0, -10, -20, 4, 6, 8}}
    },
    {
        12, EVT_HOALAC_NORMAL, 3, 1,
        "Dem nhac o truong, crush/nguoi thuong cung di!",
        {"Mua ve di quay", "O phong on bai mot minh", "Xin vao hau can de xem mien phi"},
        {{-60, 0, 0, 0, 10, 0}, {0, 0, 0, 4, -6, 0}, {0, 6, -15, 0, 9, -4}}
    },
    {
        13, EVT_HOALAC_NORMAL, 3, 1,
        "Lop to chuc chay bo quanh ho luc 5h sang!",
        {"Mua giay chay moi roi di", "Trum chan ngu tiep", "Day chay ca vong voi lop"},
        {{-75, 12, 0, 0, 0, 0}, {0, 0, 8, 0, -4, 0}, {0, 10, -18, 0, 6, -4}}
    },

    /* ===== EVT_HOALAC_BIG (6 su kien, 3 lua chon) ===== */
    {
        0, EVT_HOALAC_BIG, 3, 1,
        "Nua dem ban sot cao!",
        {"Di vien kham", "Tu nam chiu o Dom", "Uong tam thuoc roi thuc chay deadline"},
        {{-80, 0, -6, 0, 0, -4}, {0, -15, -10, 0, 0, 0}, {0, -12, -20, 0, 0, 6}}
    },
    {
        1, EVT_HOALAC_BIG, 3, 1,
        "Thay bao hoan deadline ca tuan!",
        {"Tranh thu lam truoc bai", "Ngu bu cho da", "Ru ban di choi xa stress"},
        {{0, 0, 0, 0, 0, 8}, {0, 10, 18, 0, 0, 0}, {0, 0, 8, 0, 10, 0}}
    },
    {
        2, EVT_HOALAC_BIG, 3, 1,
        "O cung hong, mat sach code assignment!",
        {"Mang di cuu du lieu", "Thuc dem code lai tu dau", "Nho ca nhom giup, no an tinh"},
        {{-80, 0, -8, 0, 0, -4}, {0, -10, -20, 3, 0, -10}, {0, 0, -8, 0, -18, -8}}
    },
    {
        3, EVT_HOALAC_BIG, 3, 1,
        "Doi cua Dom ban vo dich giai truong!",
        {"An mung cung ca doi", "Ve ngu mot giac that ngon", "Hung khi len, ngoi vao code"},
        {{0, 0, 8, 0, 10, 0}, {0, 12, 15, 0, 0, 0}, {0, 0, 6, 2, 0, 8}}
    },
    {
        4, EVT_HOALAC_BIG, 3, 1,
        "Cai nhau to voi crush/nguoi thuong!",
        {"Mua qua lam hoa", "Im lang, mac ke", "Nhan tin giai thich ca dem"},
        {{-80, 0, -8, 0, -4, 0}, {0, -6, 0, 0, -18, -5}, {0, -10, -18, 0, -5, -4}}
    },
    {
        5, EVT_HOALAC_BIG, 3, 1,
        "Anh chi khoa tren tang bo tai lieu xin!",
        {"Tu minh nghien ngam", "Chia se cho ca nhom", "Doc luot, de danh suc"},
        {{0, 0, 0, 4, 0, 6}, {0, 0, 0, 2, 10, 3}, {0, 8, 12, 0, 0, 4}}
    }
};

/* Ghi danh sach su kien ra file nhi phan (header + mang EventData).
   Tra ve 1 neu thanh cong, 0 neu loi. */
int writeEventsBinary(const char *filename, const EventData *events, int count)
{
    FILE *fp;
    EventFileHeader hdr;

    if (filename == NULL || events == NULL || count <= 0) {
        return 0;
    }
    fp = fopen(filename, "wb");
    if (fp == NULL) {
        return 0;
    }
    hdr.magic = EVENTS_BIN_MAGIC;
    hdr.version = EVENTS_BIN_VERSION;
    hdr.count = count;

    if (fwrite(&hdr, sizeof(EventFileHeader), 1, fp) != 1 ||
        fwrite(events, sizeof(EventData), (size_t)count, fp) != (size_t)count) {
        fclose(fp);
        return 0;
    }
    fclose(fp);
    return 1;
}

/* Chuyen toan bo su kien mac dinh sang file nhi phan. */
int convertEventsToBinary(const char *filename)
{
    int total = (int)(sizeof(DEFAULT_EVENTS) / sizeof(DEFAULT_EVENTS[0]));
    return writeEventsBinary(filename, DEFAULT_EVENTS, total);
}

/* Doc danh sach su kien tu file nhi phan vao vung nho cap phat dong.
   Tra ve con tro EventData* (can free() sau khi dung) va gan *count, hoac NULL neu loi. */
EventData *loadEventsBinary(const char *filename, int *count)
{
    FILE *fp;
    EventFileHeader hdr;
    EventData *ev;

    if (filename == NULL || count == NULL) {
        return NULL;
    }
    *count = 0;

    fp = fopen(filename, "rb");
    if (fp == NULL) {
        return NULL;
    }
    if (fread(&hdr, sizeof(EventFileHeader), 1, fp) != 1) {
        fclose(fp);
        return NULL;
    }
    if (hdr.magic != EVENTS_BIN_MAGIC || hdr.version != EVENTS_BIN_VERSION ||
        hdr.count <= 0 || (size_t)hdr.count > (size_t)-1 / sizeof(EventData)) {
        fclose(fp);
        return NULL;
    }
    ev = (EventData *)malloc(sizeof(EventData) * (size_t)hdr.count);
    if (ev == NULL) {
        fclose(fp);
        return NULL;
    }
    if (fread(ev, sizeof(EventData), (size_t)hdr.count, fp) != (size_t)hdr.count) {
        free(ev);
        fclose(fp);
        return NULL;
    }
    fclose(fp);
    *count = hdr.count;
    return ev;
}

/* Dam bao file nhi phan ton tai va hop le; neu chua co thi tu tao tu DEFAULT_EVENTS. */
EventData *ensureEventsBinary(const char *filename, int *count)
{
    EventData *ev = loadEventsBinary(filename, count);
    if (ev != NULL) {
        return ev;
    }
    if (!convertEventsToBinary(filename)) {
        return NULL;
    }
    return loadEventsBinary(filename, count);
}

/* Logic ham moi: chay truc tiep mot su kien da doc tu file nhi phan. */
int runEventBinary(const EventData *ev, int day, Player *p)
{
    const char *text[MAX_EVENT_OPTIONS];
    int i;
    int choice;
    int n;

    if (ev == NULL || p == NULL) {
        return 1;
    }
    n = ev->numOptions;
    if (n < 1) n = 1;
    if (n > MAX_EVENT_OPTIONS) n = MAX_EVENT_OPTIONS;

    switch (ev->category) {
    case EVT_BASIC_BIG:
        printf("\n========== EVENT BIG ==========\n");
        break;
    case EVT_BASIC_NORMAL:
        printf("\n========== NORMAL EVENT ==========\n");
        break;
    case EVT_HOALAC_BIG:
        printf("\n=== SU KIEN LON ===\n");
        break;
    default:
        break;
    }

    if (ev->showDay) {
        printf("\n[Ngay %d] %s\n", day, ev->title);
    } else {
        printf("%s\n", ev->title);
    }

    for (i = 0; i < n; i++) {
        text[i] = ev->options[i];
    }

    choice = resolveOptions(n, p, text, ev->effects);
    if (n == 3) {
        return choice == 1 ? 1 : 2;
    }
    return choice;
}

/* Tim su kien theo category va id trong mang da load tu file nhi phan. */
static const EventData *findBinaryEvent(const EventData *events, int count,
    int category, int id)
{
    int i;
    for (i = 0; i < count; i++) {
        if (events[i].category == category && events[i].id == id) {
            return &events[i];
        }
    }
    return NULL;
}

/* Logic ham moi thay the dailyEvent/eventBasic/eventHoaLac bang du lieu nhi phan. */
int dailyEventBinary(int day, int roll, Player *p, const EventData *events, int eventCount)
{
    const EventData *ev = NULL;
    int choice;

    if (day % 5 == 0) {
        int bigId = day / 5 - 1;
        if (bigId < 0 || bigId > 5) bigId = 5;
        ev = findBinaryEvent(events, eventCount, EVT_HOALAC_BIG, bigId);
    } else if (rand() % 2 == 0) {
        int eventType = rand() % 100;
        if (eventType < 20) {
            int id = rand() % 6 + 1;
            ev = findBinaryEvent(events, eventCount, EVT_BASIC_BIG, id);
        } else {
            int id = rand() % 15 + 1;
            ev = findBinaryEvent(events, eventCount, EVT_BASIC_NORMAL, id);
        }
    } else {
        int id = (day * 3 + roll) % 14;
        ev = findBinaryEvent(events, eventCount, EVT_HOALAC_NORMAL, id);
    }

    if (ev == NULL) {
        printf("[LOI] Khong tim thay su kien nhi phan cho ngay %d.\n", day);
        return 1;
    }
    choice = runEventBinary(ev, day, p);
    if (choice < 1 || choice > 3) {
        printf("[LOI] Ngay %d: su kien tra ve %d.\n", day, choice);
    }
    return choice;
}
