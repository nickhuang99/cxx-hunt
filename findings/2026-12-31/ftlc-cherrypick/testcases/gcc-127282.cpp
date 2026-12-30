constexpr bool bump(unsigned* p)  { *p += 1; return true; }
constexpr bool inner(unsigned* p) { [[assume(*p < 100)]]; return true; }

// Control: a single tracker; the modification is correctly rolled back.
constexpr unsigned plain()
{
    unsigned x = 0;
    [[assume(bump(&x))]];
    return x;
}

// The bug: inner's tracker is created and destroyed before bump runs, so
// bump's store escapes.
constexpr unsigned nested()
{
    unsigned x = 0;
    [[assume(inner(&x) && bump(&x))]];
    return x;
}

static_assert(plain()  == 0, "plain: modification leaked out of [[assume]]");
static_assert(nested() == 0, "nested: modification leaked out of [[assume]]");

int main() { }
