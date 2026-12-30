int f (int a)
{
  int b = ({ int c = 0; switch (a) { case 1: c = 1; [[fallthrough]]; case 2: c += 2; } c; });
  switch (a) { case 1: b++; [[fallthrough]]; default: b++; }
  return b;
}
