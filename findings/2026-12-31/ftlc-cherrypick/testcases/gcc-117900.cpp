// https://godbolt.org/z/MT4EdzreK
// -std=c++20

struct S {
    S(const S &) = delete;
};

using Sref = const S&;

void foo(S & s)
{
    (void)Sref{s};
}
