return [](auto xs) {
    extern int bar(decltype(xs));
    return bar(xs);
}(x);