// std::raw_storage_iterator::operator* (C++17) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/memory/raw_storage_iterator/operator*.html (本地镜像缺页，按页面主题)
#include <memory>
#include <cstdio>
int main(){ alignas(int) unsigned char buf[sizeof(int)];
  std::raw_storage_iterator<int*, int> it(reinterpret_cast<int*>(buf));
  *it = 42; ++it; printf("%d\n", *reinterpret_cast<int*>(buf)); return 0; }
