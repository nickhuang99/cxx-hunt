
struct S2 { int m3; };
struct T { double m1; S2 n4; };
struct T5 { S2 n; double m1; };

volatile double v1 = 2.5;
volatile int v2 = 3;

__attribute__((noinline)) static void dirty(void) {
    volatile unsigned char b[8192];
    for (unsigned i = 0; i < sizeof b; i++)
        b[i] = (unsigned char)(i * 181 + 0x5A);
}

__attribute__((noinline)) static void show(const char *tag, const void *p, unsigned long n) {
    __builtin_printf("%s ", tag);
    const unsigned char *q = (const unsigned char *)p;
    for (unsigned long i = 0; i < n; i++)
        __builtin_printf("%02x", q[i]);
    __builtin_printf("\n");
}

__attribute__((noinline)) static void t1(void) { T x = {v1, {v2}}; show("t1", &x, sizeof x); }
__attribute__((noinline)) static void t2(void) { T x = {2.5, {3}}; show("t2", &x, sizeof x); }
__attribute__((noinline)) static void t4(void) { T5 y = {{v2}, v1}; show("t4", &y, sizeof y); }

int main() {
    dirty(); t1();
    dirty(); t2();
    dirty(); t4();
    return 0;
}
