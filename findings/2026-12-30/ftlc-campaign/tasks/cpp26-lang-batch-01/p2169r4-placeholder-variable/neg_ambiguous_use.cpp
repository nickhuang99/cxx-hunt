int main() {
    auto _ = 42;
    auto _ = 0;
    int y = _;   // using a redeclared placeholder '_' is ill-formed
    return y;
}
