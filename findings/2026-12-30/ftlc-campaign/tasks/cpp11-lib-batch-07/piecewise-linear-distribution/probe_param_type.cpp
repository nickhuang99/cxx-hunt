#include <random>
#include <cstdio>
int main(){ double b[]={0.0,1.0,2.0}, w[]={1.0,3.0,1.0}; std::piecewise_linear_distribution<double> d(std::piecewise_linear_distribution<double>::param_type(b, b+3, w)); std::printf("n=%d\n", (int)d.densities().size()); return 0; }
