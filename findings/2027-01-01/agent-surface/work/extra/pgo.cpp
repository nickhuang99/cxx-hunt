#include <cstdio>
int hot(int x){ return x * 3 + 1; }
int cold(int x){ return x * 7 + 2; }
int main(){ long s = 0; for (int i = 0; i < 100000; ++i) s += hot(i) + (i == 0 ? cold(i) : 0); std::printf("%ld\n", s); return 0; }
