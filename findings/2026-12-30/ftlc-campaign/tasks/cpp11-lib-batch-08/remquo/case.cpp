// numeric/math/remquo — C++11 remquo / remquof / remquol (remainder + low bits of quotient)
#include <cmath>
#include <cstdio>
int main(){
  int q=99;
  double r=std::remquo(5.0,2.0,&q);
  printf("rem-5-2=%.1f q-masked=%d\n", r, q & 7);
  int q2=-99; double r2=std::remquo(29.0,4.0,&q2);
  printf("rem-29-4=%.1f q-parity1=%d\n", r2, (int)((q2&1)==1));
  int q3=0; double r3=std::remquo(-1.0,2.0,&q3);
  printf("sign-rem=%d sign-q-odd=%d\n",(int)(r3==-1.0),(int)((q3&1)!=0));
  int q4=7; double r4=std::remquof(5.0f,2.0f,&q4);
  printf("remquof=%.1f q-ok=%d\n", r4, (int)((q4&7)==2));
  int q5=5; double r5=std::remquol(5.0L,2.0L,&q5);
  printf("remquol=%.1f\n", r5);
  int q6=0; double r6=std::remquo(0.0,1.0,&q6);
  printf("zero=%d qzero=%d\n",(int)(r6==0.0),(int)(q6==0));
  return 0;
}
