// node handle is move-only
#include <unordered_set>
int main(){ std::unordered_multiset<int> s{1}; auto nh = s.extract(1); auto nh2 = nh; (void)nh2; return 0; }
