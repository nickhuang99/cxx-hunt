struct has_member {
  int is_lexed();
};

has_member operator""_mem(unsigned long long x);

int main() {
     return 0_mem.is_lexed();
}
