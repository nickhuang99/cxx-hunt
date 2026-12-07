// PR102624 minimal reproducer -- GCC crashes with SIGSEGV
// Compile: g++ -std=c++20 -fsyntax-only a.C
// Expected: an error message ("no match for call to ...")
// Actual on GCC 11.4 / 15.3 / 16.2: internal compiler error: Segmentation fault
int main() {
  [] (decltype([]{})) {} ();
}
