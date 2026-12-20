// [[no_unique_address]] member of lambda type
struct S { [[no_unique_address]] int dummy; };
int main(){ auto f = []{}; [[maybe_unused]] auto m = sizeof(f); return 0; }
