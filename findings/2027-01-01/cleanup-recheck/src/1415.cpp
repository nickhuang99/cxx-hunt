#include <unordered_set>
int main(){ std::unordered_multiset<int> a{1}; std::unordered_multiset<long> b{2L}; a.merge(b); return (int)a.size(); }
