// min repro: std::reverse_iterator<NotIter> where NotIter has no iterator_traits specialisation
#include <iterator>
struct NotIter {};
int main() { std::reverse_iterator<NotIter> r; (void)r; return 0; }
