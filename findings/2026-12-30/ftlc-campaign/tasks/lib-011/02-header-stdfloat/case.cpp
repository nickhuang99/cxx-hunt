#include <stdfloat>
#include <cstdio>
int main(){ std::float32_t f = 1.5f; printf("%zu %.1f\n", (size_t)sizeof(std::float32_t), (double)f); }
