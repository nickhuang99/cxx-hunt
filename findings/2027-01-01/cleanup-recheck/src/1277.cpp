struct S { private: int priv = 1; public: int pub = 2; };
int main() { S s; auto& [x, y] = s; return x; }
