template<auto X>
struct cw
{
    static constexpr decltype(auto) value = (X);
    static_assert(std::is_same_v<decltype(value), decltype((X))>);
};

struct Obj { int x; };

cw<Obj{10}> x;
