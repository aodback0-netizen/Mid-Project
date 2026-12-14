/* academic.c - Module Hoc tap: examScore, milestones.
   (study se viet tiep vao file nay.) */

#define TIRED_ENERGY 30      //dưới mức này thì bị trừ 1 điểm khi thi
#define EXHAUSTED_ENERGY 15  //dưới mức này thì bị trừ 2 điểm khi thi

// Điểm thi 0..10 = kiến thức / 10.
// fatigue = 1: bài thi có tính mệt mỏi, năng lượng thấp thì bị trừ điểm.
int examScore(int knowledge, int energy, int fatigue)
{
    int score = knowledge / 10;

    if (fatigue) {
        if (energy < EXHAUSTED_ENERGY) {
            score = score - 2;
        } else if (energy < TIRED_ENERGY) {
            score = score - 1;
        }
    }
    if (score < 0) {
        score = 0;
    }
    return score;
}

// Các mốc học tập (plan mục 3.2):
// ngày 5 Workshop, ngày 10 Progress Test, ngày 24 hạn Assignment, ngày 29 Practical Exam.
void milestones(int day, int knowledge, int energy, int progress,
    int *ws, int *pt, int *pe, int *submitted)
{
    switch (day) {
        case 5:
            *ws = examScore(knowledge, energy, 0);
            printf("[MOC] Workshop: %d/10\n", *ws);
            break;
        case 10:
            *pt = examScore(knowledge, energy, 1);
            printf("[MOC] Progress Test: %d/10\n", *pt);
            if (energy < TIRED_ENERGY) {
                printf("      (met nen bi tru diem)\n");
            }
            break;
        case 24:
            *submitted = (progress >= 100);
            if (*submitted) {
                printf("[MOC] Nop Assignment dung han!\n");
            } else {
                printf("[MOC] Lo han Assignment: moi xong %d%%.\n", progress);
            }
            break;
        case 29:
            *pe = examScore(knowledge, energy, 1);
            printf("[MOC] Practical Exam: %d/10\n", *pe);
            if (energy < TIRED_ENERGY) {
                printf("      (met nen bi tru diem)\n");
            }
            break;
        default:
            break;
    }
}
