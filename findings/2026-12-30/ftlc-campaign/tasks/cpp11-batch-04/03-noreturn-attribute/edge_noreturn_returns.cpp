// 03-noreturn-attribute — NEGATIVE: [[noreturn]] on a function that does return
// is ill-formed ([dcl.attr.noreturn]/2: if a function f is called ... and f returns).
// Also: [[noreturn]] applied to a variable is ill-formed ([dcl.attr.noreturn]/1).
[[noreturn]] int bad() { return 1; }
int main() { return bad(); }
