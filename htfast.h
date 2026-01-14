#ifndef _HTFAST
#define _HTFAST

// htfast.h
//
// Code for approximating psi(x,y) based on the theorem of Hildebrand
// and Tanenbaum (1986).  Uses fast approximations.

#include<math.h>
#include "util.h"
#include "Primelist.h"
#include "li.h"

class HTfast
{
  Primelist P;
  long double x,y,z,u,ubar,logx,logy,logz;
  long double alpha, alpha0, saveds;
  long double *logP, *Ps;
public:
  HTfast(): P(), logP(NULL), Ps(NULL) {}

  long double getalpha() { return alpha; }
  long double getz() { return z; }

  ~HTfast()
  {
    if(Ps!=NULL) delete[] Ps;
    if(logP!=NULL) delete[] logP;
  }

  void sety(long double yin)
  {
    int i;
    y=yin; logy=logl(y);
    z=min(y,max(5*sqrtl(y),1000));
    logz=logl(z);
    P.find(long(z));

    if(logP!=NULL) delete[] logP;
    logP=new long double[P.length()];
    for(i=0; i<P.length(); i++) logP[i]=logl(P[i]);

    if(Ps!=NULL) delete[] Ps;
    Ps=new long double[P.length()];
    saveds=0;
    for(i=0; i<P.length(); i++) Ps[i]=1;
  }

  long double psi(long double xin, long double yin)
  {
    sety(yin);
    return psi(xin);
  }
  long double psi(long double xin)
  {
    x=xin;
    logx=logl(x); 
    u=logx/logy;
    ubar = min(logx,y)/logy;
    newton();

    long double top=powl(x,alpha) * zeta(alpha);
    long double bottom=alpha * sqrtl( 2 * pi * phi2(alpha) );
    return top/bottom;
  }

  long double zeta(long double s)
  {
    sets(s);
    long double prod=1;
    for(int i=0; P[i]<=z && i<P.length(); i++)
      prod *= Ps[i]/(Ps[i]-1);
    if(z>=y) return prod;

    long double sum=0;
    for(int k=1; k<logy/s; k++)
    {
      if(-0.005<(k*s-1) && (k*s-1)<0.005)
        sum+=(logl(logy)-logl(logz))/k;
      else
        sum+= (Ei( (1-k*s)*logy ) - Ei( (1-k*s)*logz ))/k;
    }
    prod *= expl(sum);
    return prod;
  }
  long double phi1(long double s)
  {
    sets(s);
    long double sum=0;
    for(int i=0; P[i]<=z && i<P.length(); i++)
      sum += logP[i]/(Ps[i] - 1);
    if(y<=z) return -sum;
    for(int k=1; k<=logy/s; k++)
    {
      if(k*s!=1)
        sum+= (1/(1-k*s)) * (powl(y,1-k*s) - powl(z,1-k*s) );
      else
        sum+= logy-logz;
    }
    return -sum;
  }
  long double phi2(long double s)
  {
    sets(s);
    long double sum=0;
    for(int i=0; P[i]<=z && i<P.length(); i++)
      sum += Ps[i]*sqr(logP[i]/(Ps[i]-1));
    if(z>=y) return sum;

    sum += z*logl(z)/(s*(powl(z,s)-1))
         - y*logl(y)/(s*(powl(y,s)-1));
    for(int k=1; k<=logy/s; k++)
      if(-0.005<(k*s-1) && (k*s-1)<0.005)
        sum += (1/s)*(logl(y)*(0.5*logl(y)+1)-logl(z)*(0.5*logl(z)+1));
      else
        sum += (1/s)*(
          powl(y,1-k*s)/(1-k*s)*(1+logl(y)-1/(1-k*s))
          - powl(z,1-k*s)/(1-k*s)*(1+logl(z)-1/(1-k*s)) );

    return sum;
  }

  inline long double f(long double s)
    { return phi1(s)+logx; }
  inline long double g(long double s)
    { return s - f(s)/phi2(s); }

  void newton() // finds a "good" alpha
  {
    long double tolerance = min( 0.00001L, 0.1/(ubar*logx) );
    alpha0 = logl(1 + y/(5*logx) ) / logy;
    long double sprev=alpha0;
    long double s=g(sprev);
    while(abs(s-sprev)>tolerance || abs(f(s))>1)
      { sprev=s; s=g(s); }
    alpha=s;
  }

inline long double operator()(long double x)
  { return psi(x); }
inline long double operator()(long double x, long double y)
  { return psi(x,y); }


private:
  void sets(long double s)
  {
    if(s==saveds) return;
    for(int i=0; i<P.length() && P[i]<=z; i++)
      Ps[i] = powl(P[i],s);
    saveds = s;
  }

};

#endif
