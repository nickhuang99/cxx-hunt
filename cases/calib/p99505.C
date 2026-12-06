// 已知答案（c++20，-fsyntax-only）：gcc16.2=139(ICE) / gcc11=4(ICE) / clang13=1(干净拒绝，无 ICE)
// 用 cases/orig/p99505_mem_decltype.C 的单行形状（decltype([]{}) 出现在求值语境外）。
// 来源：findings/clang13-crash.md；2026-12-06 本机实测三次全部复现。
int main() {
  [] (decltype([]{})) {} ();
}
