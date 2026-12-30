constexpr const char* m = "msg";
static_assert(1 == 1, m);   // P2741R3: a plain pointer is not a valid message (no size()/data())
int main() { return 0; }
