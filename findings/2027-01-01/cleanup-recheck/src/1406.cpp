#include <compare>
struct NoSuch {};
using T = std::compare_three_way_result_t<NoSuch>;
int main() { return sizeof(T) == 1 ? 0 : 0; }
