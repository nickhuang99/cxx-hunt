#include <stdio.h>

typedef struct { int r, g, b; } color;

__attribute__((const)) static int gray(color c) { return (c.r + c.g + c.b) / 3; }

int main(void) {
    color c[3] = {{3, 3, 3}, {6, 6, 6}, {9, 9, 9}};
    for (int i = 0; i < 3; i++) printf("%d ", gray(c[i]));
    puts("");
}
