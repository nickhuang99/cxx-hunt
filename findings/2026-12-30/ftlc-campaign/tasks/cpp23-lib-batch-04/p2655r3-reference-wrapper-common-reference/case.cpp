#include <type_traits>
#include <functional>
#include <cstdio>
// P2655R3: common_reference_t of reference_wrapper should be a reference type
int main(){ std::printf("%d %d\n", (int)std::is_same_v<std::common_reference_t<int&, std::reference_wrapper<int>&>, int&>, (int)std::is_same_v<std::common_reference_t<int&, std::reference_wrapper<int>&>, int>); }
