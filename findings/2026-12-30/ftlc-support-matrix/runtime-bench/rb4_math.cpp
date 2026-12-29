#include <cmath>
#include <cstdio>
int main(){ double s=0; for(int i=0;i<30000000;i++){ s += std::sin(i*0.001)*std::cos(i*0.002) + std::sqrt((double)i); } printf("%.6f\n",s); }
