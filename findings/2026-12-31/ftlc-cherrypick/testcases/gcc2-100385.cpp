template<auto V> struct constant {
    constexpr operator auto () const noexcept { return V; }
};

void myfree(void*);

void test() {
    constant<myfree>{}(nullptr);
}
