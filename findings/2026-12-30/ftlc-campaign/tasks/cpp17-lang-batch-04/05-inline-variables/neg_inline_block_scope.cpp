// negative companion: inline specifier is not allowed on a block-scope variable.
// C++17 [dcl.inline]/2: "The inline specifier shall not be applied to a block-scope variable".
// Expected: compile error on all three compilers.
int main() {
    inline int bad = 0;
    return bad;
}
