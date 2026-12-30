// transform_view::sentinel operator- (C++20) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/ranges/transform_view/sentinel/operator-.html
#include <ranges>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{1,2,3,4,5}; auto tv = v | std::views::transform([](int x){ return x; });
  auto it = tv.begin(); printf("%ld %ld\n", (long)(tv.end() - it), (long)(tv.end() - (it+3))); return 0; }
