int main() { auto l = [=, this] { return 1; }; return l(); }
