// types/climits/FLT EVAL_METHOD — FLT_EVAL_METHOD lives in <cfloat> (C++11 [c.float]); prints the host value
#include <cfloat>
#include <cstdio>
int main(){
  std::printf("FLT_EVAL_METHOD=%d is_one_of=%d\n", (int)FLT_EVAL_METHOD,
      (int)(FLT_EVAL_METHOD==-1 || FLT_EVAL_METHOD==0 || FLT_EVAL_METHOD==1 || FLT_EVAL_METHOD==2));
  std::printf("radix=%d mant=%d dig=%d\n", FLT_RADIX, FLT_MANT_DIG, DBL_DIG);
  return 0;
}
