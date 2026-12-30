// 16 operator==(std::stop_token) (P0660R10)
// cppreference: .../en/cpp/thread/stop_token/operator_cmp.html
// Why: two tokens are equal iff they refer to the same stop state.
#include <stop_token>
#include <cstdio>

int main() {
    std::stop_source s1, s2;
    std::stop_token t1 = s1.get_token(), t1b = s1.get_token(), t2 = s2.get_token();
    printf("same=%d diff=%d\n", (int)(t1 == t1b), (int)(t1 == t2));
    printf("ne=%d %d\n", (int)(t1 != t1b), (int)(t1 != t2));

    // boundary: requesting stop doesn't change token identity
    s1.request_stop();
    printf("still=%d\n", (int)(t1 == t1b));

    // boundary: two default (empty) tokens compare equal; empty != owned
    std::stop_token e1, e2;
    printf("empty=%d %d\n", (int)(e1 == e2), (int)(e1 == t1));

    // boundary: a copied token shares the state; after swap the identity follows the state
    std::stop_token c = t1;
    std::stop_token x;
    x.swap(c);
    printf("swapped=%d\n", (int)(x == t1));
    return 0;
}
