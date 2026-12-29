#include <vector>
#include <cstdio>
int main(){ int n=400; std::vector<double> a(n*n),b(n*n),c(n*n); for(int i=0;i<n*n;i++){a[i]=i%7; b[i]=i%5;} for(int i=0;i<n;i++) for(int k=0;k<n;k++){ double x=a[i*n+k]; for(int j=0;j<n;j++) c[i*n+j]+=x*b[k*n+j]; } printf("%.1f\n",c[n*n-1]); }
