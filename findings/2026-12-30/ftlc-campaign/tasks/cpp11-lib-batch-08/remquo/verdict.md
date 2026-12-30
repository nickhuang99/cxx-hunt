# remquo — remquo/remquof/remquol

- page: numeric/math/remquo; paper: IEC 60559 remquo
- three-way: -std=c++11 -O0; gcc 16.2.0 cc=0 run=0 md5=4bb6bfdd4daa | clang 23.1.7 cc=0 run=0 md5=4bb6bfdd4daa | ftlc 0.5.5 cc=0 run=0 md5=4bb6bfdd4daa
- run_same=true
- verdict: **支持**
- note: three-way identical (md5 4bb6bfdd4daa)

Evidence: result.txt (full stdout of each side), cmd.txt (exact commands), case.cpp.
