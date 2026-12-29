// P0138R2 negative probe: copy-list-initialization of an enum is not covered.
enum class E : unsigned char { A = 1, B = 2 };
E bad = {2};
int main() { return (int)bad; }
