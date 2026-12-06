// 已知答案（c++20，-fsyntax-only）：GCC 拒绝（error: duplicate 'const'），clang 接受（仅 warning）。
// 2026-12-06 本机实测：gcc16=1 / gcc11=1 / clang13=0（只有 -Wduplicate-decl-specifier 警告）。
const const int ccx = 7;
int main(){ return ccx == 7 ? 0 : 1; }
