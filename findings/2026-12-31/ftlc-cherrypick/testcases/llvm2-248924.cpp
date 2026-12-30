extern int printf(const char *,...);
int arr[1] = { [(int)1e15 + 0x100000000 - 0x17FFFFFFF] = 13 };
int main(void){
  printf("%d\n", arr[0]);
  return 0;
}
