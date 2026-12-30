// 03-noreturn-attribute — EDGE/negative probe: [[noreturn]] on a variable
// [dcl.attr.noreturn]/1: the attribute-token noreturn specifies that a function
// does not return; it shall not be applied to anything else.
// gcc: warning only (accepted), clang: error, ftlc: accepted -> NOT a DIFF
// (DIFF requires gcc == clang). Recorded as a boundary note.
[[noreturn]] int g = 1;
int main() { return g; }
