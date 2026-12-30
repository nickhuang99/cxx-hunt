// C++23 from_range guide visible under -std=c++17 (same __FTL_SEQ_GUIDES macro as list/forward_list)
#include <deque>
#include <vector>
int main() { std::vector<int> v{1, 2}; std::deque d(std::from_range, v); return (int)d.size(); }
