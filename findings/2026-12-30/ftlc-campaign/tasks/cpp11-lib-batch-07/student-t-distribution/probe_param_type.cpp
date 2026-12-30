#include <random>
#include <cstdio>
int main(){ std::student_t_distribution<double> d(std::student_t_distribution<double>::param_type(3.5)); std::printf("n=%g\n", d.n()); return 0; }
