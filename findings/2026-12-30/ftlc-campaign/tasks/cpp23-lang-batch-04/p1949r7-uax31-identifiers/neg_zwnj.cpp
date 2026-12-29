// Negative probe: U+200C ZERO WIDTH NON-JOINER is not XID_Continue; clang rejects, gcc accepts (known gcc gap)
int b\u200c = 0;
int main() { return 0; }
