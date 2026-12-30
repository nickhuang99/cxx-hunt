#include <random>
#include <cstdio>
int main(){ std::cauchy_distribution<double> d(std::cauchy_distribution<double>::param_type(1.5, 2.5)); std::printf("a=%g b=%g\n", d.a(), d.b()); return 0; }
