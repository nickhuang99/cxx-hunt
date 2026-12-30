// NEGATIVE: explicit operator bool must NOT allow copy-initialization to bool.
struct Flag { explicit operator bool() const { return true; } };
int main() { Flag f{}; bool b = f; return b; }   // ill-formed in C++14
