#include <stdio.h>
#include <stdlib.h>
int main(){ int n=300; double *a=malloc(n*n*8),*b=malloc(n*n*8),*c=malloc(n*n*8); for(int i=0;i<n*n;i++){a[i]=i%7;b[i]=i%5;c[i]=0;} for(int i=0;i<n;i++)for(int k=0;k<n;k++){double x=a[i*n+k];for(int j=0;j<n;j++)c[i*n+j]+=x*b[k*n+j];} printf("%.1f\n",c[n*n-1]); free(a);free(b);free(c); }
