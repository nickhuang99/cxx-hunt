__interface Iface {
    void foo();
};

__interface __declspec(novtable) IfaceExplicit {
    void foo();
};

struct Impl : public Iface {
    Impl();
    void foo() override {}
};
Impl::Impl() = default;

struct ImplExplicit : public Iface {
    ImplExplicit();
    void foo() override {}
};
ImplExplicit::ImplExplicit() = default;
