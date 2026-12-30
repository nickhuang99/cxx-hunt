// probe: a failing static_assert with a user-generated message prints data()
struct Msg {
    constexpr const char* data() const { return "oops"; }
    constexpr unsigned long size() const { return 4; }
};
static_assert(false, Msg{});
int main() { return 0; }
