#include <compare>
struct SixWay {
    int v;
    bool operator==(const SixWay& o) const { return v == o.v; }
    bool operator!=(const SixWay& o) const { return v != o.v; }
    bool operator< (const SixWay& o) const { return v <  o.v; }
    bool operator> (const SixWay& o) const { return v >  o.v; }
    bool operator<=(const SixWay& o) const { return v <= o.v; }
    bool operator>=(const SixWay& o) const { return v >= o.v; }
};
int main(){ (void)std::weak_order(SixWay{1}, SixWay{2}); }
