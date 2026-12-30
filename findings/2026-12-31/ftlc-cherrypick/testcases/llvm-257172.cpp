#include <stdio.h>
#include <stdlib.h>
#include <string.h>

__attribute__((noinline)) int f(const size_t *at, int n, size_t len) {
    int *a = calloc(64, sizeof *a), s = 0;
    for (int t = 0; t < n; t++) {
        size_t i = at[t];
        a[i - 1] = 1;
        memset(a + i, 0, len * sizeof *a); /* gone at -O2 */
        for (int j = 0; j < 4; j++) s = s * 2 + a[j];
    }
    free(a);
    return s;
}

int main(void) {
    size_t at[] = {2, 1};
    printf("%d\n", f(at, 2, 3));
}
