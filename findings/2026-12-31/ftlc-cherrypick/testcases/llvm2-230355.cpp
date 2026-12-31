template<typename A_, typename B_>
struct T {
    using A = A_;
    using B = B_;
};

// Use tail-recursive form,
//      so that when it errors after recursing
//      the Accumulator tree is already 2^<depth> long
template<unsigned j, typename Accum = void>
struct S;
template<typename Accum_>
struct S<447, Accum_> {
    static constexpr const unsigned k = 0;
    using Result = Accum_;
};
template<unsigned j, typename Accum_>
struct S {
    using Result = typename S<j + 1, T<S<j + 2, Accum_>, S>>::Result;
    static constexpr const unsigned k = Result::A::k;
};

int main() {
    return (int) S<0, void>::k;
}
