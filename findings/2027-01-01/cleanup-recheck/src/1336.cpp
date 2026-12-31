#include <complex>
#include <tuple>
int main(){ std::tuple<double,double> t = std::complex<double>(1.5, 2.5); return std::get<0>(t)==1.5 ? 0 : 1; }
