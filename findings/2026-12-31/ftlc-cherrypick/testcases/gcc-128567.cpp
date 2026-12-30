int main() { 
  for (auto& r : g.e) 
    printf("%d/%d/%d ", r.duty, r.level, r.rate); 
  puts(""); 
}