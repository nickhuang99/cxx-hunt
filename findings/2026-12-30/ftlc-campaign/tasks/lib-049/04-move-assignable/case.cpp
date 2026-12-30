// C++ named requirement: MoveAssignable (C++14) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/named_req/MoveAssignable.html
#include <memory>
#include <cstdio>
int main(){ std::unique_ptr<int> a(new int(3)), b; b = std::move(a);
  printf("%d %d\n", (int)(b != nullptr), (int)(a == nullptr)); return 0; }
