// merge with a different element type is ill-formed
#include <unordered_set>
int main(){ std::unordered_multiset<int> a{1}; std::unordered_multiset<long> b{2}; a.merge(b); return 0; }
