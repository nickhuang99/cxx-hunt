template<int... Is> constexpr int f() { return Is...[2]; }
static_assert(f<1, 2>() == 0);
int main() { return 0; }
