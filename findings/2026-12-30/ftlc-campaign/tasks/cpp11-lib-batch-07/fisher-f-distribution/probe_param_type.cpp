#include <random>
#include <cstdio>
int main(){ std::fisher_f_distribution<double> d(std::fisher_f_distribution<double>::param_type(3.5, 4.5)); std::printf("m=%g n=%g\n", d.m(), d.n()); return 0; }
