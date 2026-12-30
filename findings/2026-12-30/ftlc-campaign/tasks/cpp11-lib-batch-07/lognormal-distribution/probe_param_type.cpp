#include <random>
#include <cstdio>
int main(){ std::lognormal_distribution<double> d(std::lognormal_distribution<double>::param_type(1.5, 2.5)); std::printf("m=%g s=%g\n", d.m(), d.s()); return 0; }
