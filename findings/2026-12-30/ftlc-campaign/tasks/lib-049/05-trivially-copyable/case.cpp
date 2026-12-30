// C++ named requirement: TriviallyCopyable (C++14) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/named_req/TriviallyCopyable.html
#include <type_traits>
#include <cstring>
#include <cstdio>
struct S { int x; double y; };
int main(){ S a{1, 2.5}, b{}; std::memcpy(&b, &a, sizeof a);
  printf("%d %d %.1f\n", (int)std::is_trivially_copyable<S>::value, b.x, b.y); return 0; }
