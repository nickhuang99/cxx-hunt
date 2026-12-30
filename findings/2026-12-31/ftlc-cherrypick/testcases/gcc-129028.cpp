int out[16];
#pragma omp parallel for simd
for (int i = 0; i < 16; ++i) {
    int sum = 0;
    for (int x : {1, 2}) sum += x;
    out[i] = sum;
}
std::printf("%d %d %d %d\n", out[0], out[1], out[2], out[3]);
for (int x : out) if (x != 3) return 1;