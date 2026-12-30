#include <format>
int main(){ auto s = std::format("{:d}", 3.5); return (int)s.size(); }
