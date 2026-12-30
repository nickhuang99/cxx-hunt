echo "int main() {}" > test.c
clang test.c
lldb -o "expr (int())_start" -o quit a.out
