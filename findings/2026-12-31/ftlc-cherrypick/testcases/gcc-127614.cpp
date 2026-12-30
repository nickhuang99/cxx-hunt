template<typename t>
struct base {
    bool constexpr static b1 = requires { t::d; }; // declaration instantiated, definition not instantiated, ok
    auto constexpr static b2 = requires { t::d; }; // declaration instantiated, definition not instantiated, error, definition should be instantiated
    decltype(auto) constexpr static b3 = requires { t::d; }; // error also occurs with placeholder type decltype(auto), not just auto
    // int            constexpr static base_var4 = t::d; // well-formed, ok
    // auto           constexpr static base_var5 = t::d; // ill-formed, ok
    // decltype(auto) constexpr static base_var6 = t::d; // ill-formed, ok
};
struct deri : base<deri> {
    auto constexpr static d = 0;
};

auto main() -> int {
    static_assert(deri::b1); // ok
    static_assert(!deri::b2); // error
    static_assert(!deri::b3); // error
}
