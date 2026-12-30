#include <ranges>
#include <vector>
int main(){ std::vector<int> v{1,2,3}; std::ranges::take_view<std::ranges::ref_view<std::vector<int>>> tv = {v, 2}; (void)tv; }
