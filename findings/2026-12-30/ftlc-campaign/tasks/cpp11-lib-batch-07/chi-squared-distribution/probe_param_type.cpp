#include <random>
#include <cstdio>
int main(){ std::chi_squared_distribution<double> d(std::chi_squared_distribution<double>::param_type(3.5)); std::printf("n=%g\n", d.n()); return 0; }
