constexpr int arr[2] = {3, 4};
constexpr auto [x, y] = arr;
static_assert(x == 3 && y == 4);
int main() { return 0; }
