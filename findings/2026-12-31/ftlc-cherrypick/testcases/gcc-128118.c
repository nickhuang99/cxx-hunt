int puts(const char*);
enum exit_code : int { EXIT_OK = 0 };
enum exit_code main() {
  puts("oops!");
}