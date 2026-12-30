template<class... T> requires (true && ...) int g(T...) { return 1; }
int main() { return g(1, 2); }
