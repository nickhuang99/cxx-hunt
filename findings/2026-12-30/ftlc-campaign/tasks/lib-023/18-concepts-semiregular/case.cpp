#include <concepts>
#include <cstdio>
#include <type_traits>
struct SemiregOK { int v=0; SemiregOK()=default; SemiregOK(const SemiregOK&)=default; SemiregOK& operator=(const SemiregOK&)=default; bool operator==(const SemiregOK&) const = default; };
struct MoveOnly { MoveOnly()=default; MoveOnly(MoveOnly&&)=default; MoveOnly& operator=(MoveOnly&&)=default; };
struct NoEq { int v=0; };
struct BadDtor { ~BadDtor() = delete; };
int main(){
  std::printf("semireg=%d %d %d %d\n", (int)std::semiregular<int>, (int)std::semiregular<SemiregOK>, (int)std::semiregular<MoveOnly>, (int)std::semiregular<NoEq>);
  std::printf("semireg_neg=%d %d\n", (int)std::semiregular<BadDtor>, (int)std::semiregular<NoEq>);
  std::printf("regular=%d %d %d\n", (int)std::regular<int>, (int)std::regular<SemiregOK>, (int)std::regular<NoEq>);
  std::printf("reg_vs_semi=%d %d\n", (int)std::semiregular<NoEq>, (int)std::regular<NoEq>);
}
