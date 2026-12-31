struct Outer
{
    struct Inner
    {
        Inner(int arg = 23);
    };
    static inline Inner  x{};    // (1)
};