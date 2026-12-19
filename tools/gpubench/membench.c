#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
static double now(void){struct timespec t;clock_gettime(CLOCK_MONOTONIC,&t);return t.tv_sec+t.tv_nsec*1e-9;}
int main(){size_t n=64<<20;char*a=malloc(n),*b=malloc(n);memset(a,1,n);memset(b,2,n);
 double best=1e9;for(int r=0;r<5;r++){double t=now();memcpy(b,a,n);__asm__ volatile("" ::"r"(b):"memory");double d=now()-t;if(d<best)best=d;}
 printf("memcpy %.2f GB/s (read+write %.2f GB/s)\n",n/best/1e9,2*n/best/1e9);
 best=1e9;for(int r=0;r<5;r++){double t=now();memset(a,r,n);__asm__ volatile("" ::"r"(a):"memory");double d=now()-t;if(d<best)best=d;}
 printf("memset %.2f GB/s\n",n/best/1e9);return a[5]+b[7];}
