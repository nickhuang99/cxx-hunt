// min repro: std::make_reverse_iterator(NotIter{})
#include <iterator>
struct NotIter {};
int main() { auto r = std::make_reverse_iterator(NotIter{}); (void)r; return 0; }
