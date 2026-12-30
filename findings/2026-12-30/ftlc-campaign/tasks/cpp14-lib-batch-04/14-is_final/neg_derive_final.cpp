// negative probe: deriving from a final class is ill-formed
struct F final {};
struct D : F {};
int main() { return 0; }
