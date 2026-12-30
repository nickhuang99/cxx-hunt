# nan-fn — nan/nanf/nanl

- page: numeric/math/nan; paper: C99/C++11 NaN with payload
- three-way: -std=c++11 -O0; gcc 16.2.0 cc=0 run=0 md5=2c70ba82419c | clang 23.1.7 cc=0 run=0 md5=2c70ba82419c | ftlc 0.5.5 cc=0 run=0 md5=2c70ba82419c
- run_same=true
- verdict: **支持**
- note: three-way identical (md5 2c70ba82419c)

Evidence: result.txt (full stdout of each side), cmd.txt (exact commands), case.cpp.
