// Control: after the fix this is what GCC 15.3.0+patch prints.
// The <...> marks where the printer stopped recursing.
int main() {
  [] (decltype([]{})) {} ();
}
