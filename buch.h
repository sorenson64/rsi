#ifndef _BUCH
#define _BUCH

// buch.h
//
// function to compute the exact value of psi(x,y) for *small* y

#include <iostream>
#include <cmath>
#include "Primelist.h"

class buch
{

static Primelist P;

static int log2(int64_t x)
{
  for(int i=0; i<=64; i++)
    if(x>>i <= 1) return i;
  return 64;
}

static int64_t recur(int64_t x, int i)
{
  if(x<1) return 0;
  if(x==1) return 1;
  if(i==0) // return 1+long(log2l(x));
    return 1+log2(x);
  if(P[i]>=x) return x;

  int64_t q,sum=0;
  long p=P[i];
  for(q=1; q<=x; q*=p)
    { sum+=recur(x/q,i-1); }
  return sum;
}

};

int64_t buchstab(int64_t x, int64_t y)
{
  buch b;
  b.P.find(y);
  return b.recur(x,b.P.length()-1);
}

#endif
