// probe: C++17 node handle extract() must NOT exist under -std=c++11
#include <unordered_set>
int main() { std::unordered_multiset<int> s{1,2}; auto nh = s.extract(1); return (int)nh.empty(); }
