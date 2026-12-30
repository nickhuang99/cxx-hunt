# fma — fma/fmaf/fmal

- page: numeric/math/fma; paper: IEC 60559 fused multiply-add (C99/C++11)
- three-way: -std=c++11 -O0; gcc 16.2.0 cc=0 run=0 md5=17564bb350e6 | clang 23.1.7 cc=0 run=0 md5=17564bb350e6 | ftlc 0.5.5 cc=0 run=0 md5=17564bb350e6
- run_same=true
- verdict: **支持**
- note: three-way identical (md5 17564bb350e6)

Evidence: result.txt (full stdout of each side), cmd.txt (exact commands), case.cpp.
