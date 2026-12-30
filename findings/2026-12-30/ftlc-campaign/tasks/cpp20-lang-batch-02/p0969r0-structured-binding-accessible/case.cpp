// P0969R0 DR17: Allow structured bindings to accessible members
// [why] Before the DR, in case 3 (no anonymous union, all non-static data
// members of the class itself or of a direct base) the members were required to
// be public; after the DR they only need to be accessible in the context of the
// declaration (cppreference language/structured_binding.html DR P0969R0).
#include <cstdio>

struct S {
private:
    int priv = 5;
    friend int probe_friend(S& s) {
        auto& [x, y] = s;   // case 3: bind to the data members; accessible from a
        return x * 10 + y;  // friend context (ill-formed before P0969R0)
    }
public:
    int pub = 6;
    int probe_member() {
        auto& [x, y] = *this;  // member context: accessible
        return x + y;
    }
};

int main() {
    S s;
    std::printf("%d %d\n", probe_friend(s), s.probe_member());
    return 0;
}
