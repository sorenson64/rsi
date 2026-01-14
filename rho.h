#ifndef _RHO
#define _RHO
#include <iostream>
#include <cmath>
using namespace std;

// rho.h
//
// Code for approximating Dickman's rho function.
// It is implemented as a class with static-only functions and data.
//
// Sample use:
//
//     long double u = logl(x)/logl(y);
//     long double psiofxy = x * rho(u);
//
// Accuracy: with n=100 (the default):
//   5 digits of accuracy up to u=100
//   4 digits of accuracy up to u=500
//   3 digits of accuracy up to u=1000

class Rho
{
long double *A;
int status; // assumed zero by default
int n;
int umax;
int Alen;

public:

Rho(int nin=100, int umaxin=30)
// Precomputes rho(u) using Simpson's rule, and stores it in A[].
{
  n=nin + nin%2; // n *must* be even!
  umax=umaxin;
  Alen=n*umax+1;
  //if(A!=NULL) delete[] A;
  A=new long double[Alen];

  int i,j;
  for(i=0; i<n; i++)
    A[i]=1;
  for(i=n; i<2*n; i++)
    A[i]=1-logl((1.0L*i)/n);
  for(i=2*n; i<Alen; i++)
  {
    long double sum=A[i-n];
    for(j=1; j<n; j+=2) sum+= 4*A[i-n+j];
    for(j=2; j<n; j+=2) sum+= 2*A[i-n+j];
    A[i]=sum/((3.0L*i)-1);
  }
  status=1;
}

long double rho(long double u)
// Computes rho(u).
{
  //if(status==0) init();
  if(u<=1)
    return 1;
  else if(u<=2)
    return 1-logl(u);
  else if(u<=umax)
    return A[int64_t(round(u*n))];
  else
    return 0;
}

~Rho() { delete[]A; }

};

long double rho(long double u)
{ 
  static Rho *r;
  if(r==NULL) { r=new Rho(); }
  return r->rho(u); 
}

#endif
