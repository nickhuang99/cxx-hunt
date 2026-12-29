// negative companion: names declared by the init-statement are in the if statement's own scope
// ([stmt.if]/3: "are in the same scope, which is also the scope of both statements") -> not visible after.
// Expected: compile error on all three compilers.
int main() {
    if (int scoped = 1; scoped) {
    }
    return scoped;
}
