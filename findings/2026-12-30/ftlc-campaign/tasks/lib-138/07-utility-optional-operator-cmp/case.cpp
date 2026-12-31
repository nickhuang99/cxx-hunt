#include <optional>
#include <cstdio>
int main() {
    std::optional<int> a(1), b(2), n;
    std::printf("a<b=%d b>a=%d n<a=%d n==n=%d a==1=%d\n",
        (int)(a < b), (int)(b > a), (int)(n < a), (int)(n == n), (int)(a == 1));
    return 0;
}
