// C++ named requirement: MoveConstructible (C++14) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/named_req/MoveConstructible.html
#include <memory>
#include <cstdio>
#include <type_traits>
int main(){ std::unique_ptr<int> a(new int(3)); std::unique_ptr<int> b(std::move(a));
  printf("%d %d\n", (int)(b != nullptr), (int)std::is_move_constructible<std::unique_ptr<int>>::value); return 0; }
