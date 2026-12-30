// 04-carries-dependency — NEGATIVE: [[carries_dependency]] on a non-function,
// non-parameter declaration ([dcl.attr.depend]/1).
// gcc and ftlc accept (warning/ignored); clang rejects -> NOT a DIFF.
[[carries_dependency]] int g = 1;
int main() { return g; }
