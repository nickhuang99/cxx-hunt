#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>

typedef bool v31i1 __attribute__((ext_vector_type(31)));
typedef int8_t v31i8 __attribute__((ext_vector_type(31)));

__attribute__((noinline))
v31i8 do_sel(v31i1 m, v31i8 a, v31i8 b) {
    return m ? a : b;
}

int main(void) {
    v31i8 a = {0}, b = {0};
    v31i1 m = {0};
    for (int i = 0; i < 31; i++) {
        a[i] = (int8_t)(i + 1);
        b[i] = (int8_t)(-(i + 1));
        m[i] = 1;
    }
    v31i8 r = do_sel(m, a, b);
    int bad = 0;
    for (int i = 0; i < 31; i++)
        if (r[i] != a[i]) { printf("lane %d: got %d, expected %d\n", i, (int)r[i], (int)a[i]); bad++; }
    printf("total_mismatches=%d\n", bad);
    return 0;
}
