// Minimal repro: ftlc's std::vector<int>::iterator is literally int* (raw pointer),
// not a class type (~__normal_iterator). So a sentinel that only compares int* with int*
// wrongly satisfies sentinel_for<Snt, vector<int>::iterator>, and the identity of the
// iterator type leaks to user code (is_same_v<typename, int*> == true).
#include <iterator>
#include <vector>
#include <type_traits>
#include <cstdio>
struct Snt {
  int* end = nullptr;
  friend bool operator==(int* p, Snt s){ return p == s.end; }
  friend bool operator==(Snt s, int* p){ return p == s.end; }
};
int main(){
  using VI = std::vector<int>::iterator;
  std::printf("vi_is_intptr=%d snt_vi=%d\n",
    (int)std::is_same_v<VI, int*>,
    (int)std::sentinel_for<Snt, VI>);
  return 0;
}
