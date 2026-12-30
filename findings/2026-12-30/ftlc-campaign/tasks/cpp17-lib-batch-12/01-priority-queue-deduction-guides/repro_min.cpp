// guide (7) (std::from_range) is since C++23: must be rejected / absent under -std=c++17
#include <queue>
#include <vector>
int main(){ std::vector<int> v{1,2}; std::priority_queue pq(std::from_range, v); return (int)pq.size(); }
