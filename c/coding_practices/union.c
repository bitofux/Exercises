/*
 * PROJECT : EXERCISES
 * FILE    : union.c
 * AUTHOR  : bitofux
 * DATE    : 2026-12-07
 * BRIEF   : 联合体
 */
#include <stdio.h>
#include <string.h>

enum Type { INT, DOUBLE, STRING };

union Data {
    int x;
    double y;
    char z[32];
};

typedef struct {
    enum Type type;

    union Data data;
} Info;

int main(void) {
#if 0
    union Data d1 = {.x = 20};

    printf("d1.x = %d\n", d1.x);

    d1.y = 20.2;
    printf("d1.y = %lf\n", d1.y);

    strcpy(d1.z,"bitofux");

    printf("d1.z = %s\n",d1.z);
    printf("d1.x = %d\n", d1.x);
    printf("d1.y = %lf\n", d1.y);
#endif

    Info info = {.type = INT, .data.x = 20};

    if (info.type == INT) {
        printf("data.x = %d\n", info.data.x);
    }

    info.data.y = 20.2;
    info.type = DOUBLE;

    if (info.type == DOUBLE) {
        printf("data.y = %lf\n", info.data.y);
    }

    return 0;
}
