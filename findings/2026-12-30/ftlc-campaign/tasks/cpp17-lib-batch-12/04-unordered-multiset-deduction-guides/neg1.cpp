// braced list with mixed types cannot deduce T
#include <unordered_set>
int main(){ std::unordered_multiset bad{1, 2u}; return (int)bad.size(); }
