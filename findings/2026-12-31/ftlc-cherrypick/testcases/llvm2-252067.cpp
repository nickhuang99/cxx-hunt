constexpr int f(int y) {
    switch (1)
        for (y = 0; 0;)
        case 1:;
    return y;
}
int main() {
    // return f(7); // This returns 7 correctly on Clang, without constant evaluation
    constexpr auto x = f(7);
    return x;
}
