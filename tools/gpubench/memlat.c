// Pointer-chase memory latency (random), shows DRAM latency => DDR clock sanity check.
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
static double now(void){struct timespec t;clock_gettime(CLOCK_MONOTONIC,&t);return t.tv_sec+t.tv_nsec*1e-9;}
int main(int c,char**v){
  for(size_t mb=1; mb<=64; mb*=4){
    size_t n=mb*1024*1024/sizeof(void*); void**a=malloc(n*sizeof(void*)); size_t*idx=malloc(n*sizeof(size_t));
    size_t stride=8; size_t m=n/stride; for(size_t i=0;i<m;i++) idx[i]=i*stride;
    srand(1); for(size_t i=m-1;i>0;i--){size_t j=rand()%(i+1);size_t t=idx[i];idx[i]=idx[j];idx[j]=t;}
    for(size_t i=0;i<m;i++) a[idx[i]]=&a[idx[(i+1)%m]];
    void**p=&a[idx[0]]; size_t iters=4000000; double t0=now();
    for(size_t i=0;i<iters;i++) p=(void**)*p;
    double dt=now()-t0; printf("%3zu MB: %.1f ns/load %p\n",mb,dt/iters*1e9,(void*)p);
    free(a);free(idx);
  }
}
