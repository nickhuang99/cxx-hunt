// C++ named requirement: NullablePointer (C++14) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/named_req/NullablePointer.html
#include <memory>
#include <cstdio>
int main(){ std::unique_ptr<int> p; bool e = (p == nullptr); p.reset(new int(5));
  printf("%d %d\n", (int)e, (int)(p != nullptr)); return 0; }
