// P0962R1 DR11: Relaxing the range-for loop customization point finding rules
// [why] Before the DR, if either a member begin() or end() was found range-for
// committed to the member interpretation; P0962R1 says member interpretation
// is used only if BOTH member begin() and end() are present, otherwise ADL
// begin()/end() is tried (cppreference language/range-for.html DR P0962R1).
#include <cstdio>

struct BaseWithEnd {
    int end() const { return -1; }   // an end() member but no begin() member
    int payload = 7;
};
struct Range : BaseWithEnd {
    int* data() { return &payload; }
};

// ADL begin/end pair for Range (non-member)
int* begin(Range& r) { return &r.payload; }
int* end(Range& r) { return &r.payload + 1; }

int main() {
    Range r;
    int sum = 0;
    for (int v : r) sum += v;    // P0962R1: members not used -> ADL pair
    std::printf("%d\n", sum);
    return 0;
}
