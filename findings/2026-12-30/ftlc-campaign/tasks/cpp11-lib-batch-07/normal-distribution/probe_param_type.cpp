#include <random>
#include <cstdio>
int main(){ std::normal_distribution<double> d(std::normal_distribution<double>::param_type(1.5, 2.5)); std::printf("mean=%g stddev=%g\n", d.mean(), d.stddev()); return 0; }
