#include <cmath>
#include <cstdio>
#include <type_traits>
template<class T> int kind(){return std::is_same<T,float>::value?1:std::is_same<T,double>::value?2:std::is_same<T,long double>::value?3:0;}
#define T(e) printf("%-42s kind=%d\n", #e, kind<decltype(e)>())
int main(){
  T(std::fabs(1.0f)); T(std::fabs(1.0L)); T(std::fmod(1.0f,2.0f)); T(std::fmod(1,2));
  T(std::remainder(1.0f,2.0f)); T(std::remquo(1.0f,2.0f,(int*)0)); T(std::fma(1.0f,2.0f,3.0f));
  T(std::fmax(1.0f,2.0f)); T(std::fmin(1.0f,2.0f)); T(std::fdim(1.0f,2.0f)); T(std::fdim(1,2));
  T(std::exp(1.0f)); T(std::exp2(1.0f)); T(std::expm1(1.0f)); T(std::log(1.0f)); T(std::log10(1.0f));
  T(std::log2(1.0f)); T(std::log1p(1.0f)); T(std::pow(1.0f,2.0f)); T(std::pow(2.0f,2));
  T(std::nanf("")); T(std::nan(""));
  return 0;
}
