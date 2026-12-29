// negative companion: a STANDARD attribute in an inapplicable position is not ignorable.
// C++17 [dcl.attr.noreturn]: [[noreturn]] applies only to the declarator-id of a function declaration.
// Expected: compile error / diagnostic on all three compilers.
int [[noreturn]] not_a_function = 0;

int main() {
    return not_a_function;
}
