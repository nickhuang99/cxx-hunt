// P0969R0 counter-example: private data members are NOT accessible in the
// context of a structured binding declared outside the class -> must be
// ill-formed (this is the DIFF: ftlc accepts, gcc/clang reject).
struct S { private: int priv = 1; public: int pub = 2; };
int main() { S s; auto& [x, y] = s; return x; }
