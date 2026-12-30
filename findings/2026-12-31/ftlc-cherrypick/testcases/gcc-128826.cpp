Empty e;          // or [[no_unique_address]] Empty e;, or struct S : Empty
union {
    int i;
    int big[32];
};
constexpr S() : i(5) {}