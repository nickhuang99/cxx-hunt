/**/
_Bool a[] = {
#embed __FILE__ limit(2)
};
int main(void) {
  __builtin_printf("%d %d\n", a[0], a[1]);
  return a[1] != 1;
}
