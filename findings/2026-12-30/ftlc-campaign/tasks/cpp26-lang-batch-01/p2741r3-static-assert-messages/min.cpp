// minimal: static_assert with a non-literal pointer message must be ill-formed (P2741R3)
constexpr const char* m = "msg";
static_assert(1 == 1, m);
int main() { return 0; }
