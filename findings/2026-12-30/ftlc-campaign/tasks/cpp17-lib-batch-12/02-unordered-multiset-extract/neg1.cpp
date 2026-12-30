// extract is not callable with an unrelated argument type
#include <unordered_set>
int main(){ std::unordered_multiset<int> s{1}; auto nh = s.extract("x"); (void)nh; return 0; }
