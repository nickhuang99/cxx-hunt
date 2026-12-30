// neg: compare_three_way_result<No>::type does not exist
#include <compare>
int main() { using T = std::compare_three_way_result_t<struct NoSuchStruct>; (void)sizeof(T*); return 0; }
