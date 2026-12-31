int(*f)(int) = [](auto t) -> decltype([=] { return t; } ()) { return t; };
int main() { return 0; }
