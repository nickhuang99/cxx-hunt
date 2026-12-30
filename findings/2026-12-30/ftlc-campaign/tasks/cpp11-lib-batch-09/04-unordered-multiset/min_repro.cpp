// min repro: C++17 extract()/merge() must not exist under -std=c++11
#include <unordered_set>
int main() { std::unordered_multiset<int> s{1,2}; auto nh = s.extract(1); return (int)nh.empty(); }
