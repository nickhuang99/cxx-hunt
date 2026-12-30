// 09-range-for — NEGATIVE: range-for over a type with no begin/end is ill-formed.
struct NoRange { int x; };
int main() {
    NoRange n{1};
    for (int x : n) { (void)x; }
    return 0;
}
