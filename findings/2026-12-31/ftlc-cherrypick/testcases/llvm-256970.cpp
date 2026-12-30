typedef void F(global int*);
kernel F k;
kernel void k(global int* p) { p[0] = 1; }
