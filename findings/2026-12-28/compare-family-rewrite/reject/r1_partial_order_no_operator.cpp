#include <compare>
struct NoSixWay { int v; };
int main(){ (void)std::partial_order(NoSixWay{1}, NoSixWay{2}); }
