<!-- doc-class: normative -->
# 笔记 03：编译矩阵方法修正 —— 同一个 clang 默认链的 libstdc++ 年代不同会给出相反的 rc

## 事实（今天实测）
本机 `tools/compilers.sh` 的 8 编译器矩阵里，clang 的 `-isystem /usr/include/c++/11` 固定指到系统 libstdc++-11；
而 gcc 11.4 用的也是 libstdc++-11；gcc 14.4/15.3/16.2 各用自己安装的（14/15/16）头文件。

今天写 chrono 的 3 页 `operator<<`（hh_mm_ss/weekday/month_day）时，8 编译器矩阵给出：
- gcc11.4 = 1，clang13/17/22/23 = 1（因为都拿 libstdc++-11）；
- gcc14.4/15.3/16.2 = 0。

看错误信息：`no match for 'operator<<' (operand types are 'std::ostream' and 'std::chrono::weekday')`。
这是 **libstdc++ 11 头文件里没有 C++20 的 chrono 流输出**（P1466/P1361 等的实现是后加的），不是代码本身不合 C++20。

## 修正后的矩阵（matrix.tsv 10 列）
- 列 1-8：原 8 编译器默认链（保留原样，如实记录 libstdc++ 11 下的 1）；
- 列 9：`clang13/17/22/23 --gcc-install-dir=/mnt/sda1/gccdev/install`（libstdc++ 16.2）→ **全 0**；
- 列 10：`run_gcc16`（gcc 16.2 真编真跑，LD_LIBRARY_PATH=.../install/lib64）→ 全 0，输出与页面 `|output=` 逐行一致。

## 判据（今后写 cppref 例子的固定一步）
1. 先 `-fsyntax-only` 看的是「代码是否符合标准」还是「这个实现有没有这套库」——若是后者（缺实现），要记成**实现年代**差异，不能写「例子编译失败」；
2. 对 C++20+ 的 chrono/format/ranges 一类，clang 必须另测 `--gcc-install-dir`（libstdc++ 16.2）这一列；
3. 结论以**真编真跑**（gcc 16.2，LD_LIBRARY_PATH）为准，页面 `|output=` 必须来自这次真跑。
