Foo foo;
static_for<int, 0, 3>([&](auto i) {
    [&]() {
        auto local_i = decltype(i)();
        foo.print<local_i>();
    }();
});
return 0;