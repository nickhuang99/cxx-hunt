// probe: C++17 try_emplace() must NOT exist under -std=c++11
#include <unordered_map>
int main() { std::unordered_map<int,int> m; auto p = m.try_emplace(1, 2); return (int)p.second; }
