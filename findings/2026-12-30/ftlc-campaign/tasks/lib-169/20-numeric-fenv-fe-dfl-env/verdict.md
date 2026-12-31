# 20-numeric-fenv-fe-dfl-env — FE_DFL_ENV

- **Feature**: FE_DFL_ENV
- **cppreference（本地镜像）**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/numeric/fenv/FE_DFL_ENV.html`
- **规范**: C++11 (N3337)
- **flags**: -std=c++11 -O0（三方一律）
- **判定**: **支持**
- **实测**: gcc cc=0 / clang cc=0 / ftlc cc=0 ; run_same=true
  - gcc run=0 md5=a5d804196a19356c811d0f48df966141 ; clang run=0 md5=a5d804196a19356c811d0f48df966141 ; ftlc run=0 md5=a5d804196a19356c811d0f48df966141
  - gcc out: `'get=0 set_dfl=0 ok=1\n'`
- **用例**: `case.cpp`；复现命令 `cmd.txt`；完整输出 `result.txt`
- **备注**: wave-4 re-run (was not_run): three-way cc=0 run=0 md5 identical; out=get=0 set_dfl=0 ok=1
- **环境**: ftlc 0.5.9 (x64-linux) / g++ (GCC) 16.2.0 / clang version 22.1.8 ; 沙盒 /tmp/ftlc-w4-j3kutthj
