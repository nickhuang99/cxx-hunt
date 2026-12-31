template <typename C, typename... Ss> 
struct continuation {
    using type = typename C::template f<F<Ts, Ss>...>;
};  