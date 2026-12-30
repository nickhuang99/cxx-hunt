#include <random>
int main() { std::philox4x32 e(1); return (int)(e() & 1); }
