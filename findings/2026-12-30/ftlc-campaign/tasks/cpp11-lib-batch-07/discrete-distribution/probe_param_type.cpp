#include <random>
#include <cstdio>
int main(){ double w[]={1.0,2.0,3.0}; std::discrete_distribution<int> d(std::discrete_distribution<int>::param_type(w, w+3)); std::printf("size=%d\n", (int)d.probabilities().size()); return 0; }
