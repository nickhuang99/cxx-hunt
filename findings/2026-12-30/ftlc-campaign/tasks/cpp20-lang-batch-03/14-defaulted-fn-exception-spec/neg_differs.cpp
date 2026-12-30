// DR11: a defaulted function with a different exception spec than implicit is defined as deleted.
// Here: defaulted move ctor declared noexcept(true) but member type's move could throw -> deleted.
struct ThrowingMove { ThrowingMove() {} ThrowingMove(const ThrowingMove&) {} ThrowingMove(ThrowingMove&&) noexcept(false) {} ThrowingMove& operator=(const ThrowingMove&) { return *this; } };
struct G {
    ThrowingMove t;
    G() = default;
    G(G&&) noexcept = default;   // explicit noexcept(true) != implicit noexcept(false) -> defined as deleted
};
int main() {
    G g1{}; G g2(static_cast<G&&>(g1));
    return 0;
}
