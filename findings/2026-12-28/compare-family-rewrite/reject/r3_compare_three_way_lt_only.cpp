#include <compare>
struct LtOnly {
    int v;
    bool operator==(const LtOnly& o) const { return v == o.v; }
    bool operator< (const LtOnly& o) const { return v <  o.v; }
};
int main(){ (void)std::compare_three_way{}(LtOnly{1}, LtOnly{2}); }
