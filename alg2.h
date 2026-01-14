#ifndef _ALG2
#define _ALG2

#include <vector>
#include <iostream>
#include <cstdint>
#include <cmath>
#include "smallprimes.h"
#include "ht.h"

using namespace std;

class alg2
{
  bool demo=false;

  public:

  typedef vector<int64_t> stack;
  typedef vector<stack> slist;

  Smallprimes p;
  HT ht;

  private:

  inline long double f(long double t, long double x, long double k)
  {
    return ht.psi(x,t)-(k+1);
  }

  long double illinois(long double a, long double b, 
    long double x, long double k)
  // usually start with a=2.5, b=y to bracket the root
  {
    long double fa=f(a,x,k); // expect fa<0
    long double fb=f(b,x,k); // expect fb>0
    if(fb<=0) return b;

if(demo) cout << "Illinois:" << endl;
if(demo) cout << " a=" << a << " " << fa << endl;
if(demo) cout << " b=" << b << " " << fb << endl;

    long double c, fc, fcprev;
    fc=fb;
    long double ascale=1, bscale=1;
    int count=0;
    bool bisection=false;
    while(labs(b-a)>=2)
    {
      if(labs(b-a)<10 || labs(b-a)<2*logl(b)) bisection=true;
      if(bisection) c=(a+b)/2;
      else
        c=(a*fb*bscale - b*fa*ascale)/(fb*bscale-fa*ascale);
      fcprev=fc;
      fc=f(c,x,k);

if(demo) cout << "c="<< c << " " << fc << endl;

      //if(labs(c-a)<=1 || labs(b-c)<=1) break;
      if(c>b || c<a) break; // something's broken!

      ascale=bscale=1;
      bool sameside=(fc*fcprev>0);
      bool aside=(fc*fa>0);
      bool bside=!aside;

      bisection=false;
      if(sameside)
      {
        count++;
        if(aside) ascale=0.5;
        if(bside) bscale=0.5;
        if(count>2) bisection=true;
      }
      else count=0;

      if(aside) {a=c; fa=fc;}
      if(bside) {b=c; fb=fc;}
if(demo) cout << " a=" << a << " " << fa << endl;
if(demo) cout << " b=" << b << " " << fb << endl;
    }

    return (a+b)/2;
  }

  long double find(long double x, int64_t y, long double k,
                   int64_t &p1, int64_t&p2)
  {
    // handle p2==2, p2==3
    if(k+1 <= logl(x)/logl(2)+1) 
      { p1=1; p2=2; return k-1; }

    if(k+1 <= ht.psi(x,3))
      { p1=2; p2=3; return k-int64_t(logl(x)/logl(2)+1); }

    // use illinois algorithm to find t
    long double t=illinois(4,y,x,k);
if(demo) cout << "t=" << t << endl;

    // search primelist for p1<t<=p2
    
    // p[a] < t <=p[b] brackets t
    int64_t a=1, b=p.length()-1, c;

    // binary search is OK here
    while(b-a>1)
    {
      c=(a+b)/2;
      if(p[c]<t) a=c; else b=c;
    }
    p2=p[b]; p1=p[b-1];

    // adjust if need be
    while(ht.psi(x,p1)>k) { b--; p2=p1; p1=p[b-1]; }

if(demo) cout << "p1="<<p1<<" p2="<<p2<< endl;

    return k-ht.psi(x,p1);
  }

  public:

  void branch(long double x, int64_t y, long double k, stack & S)
  {
    if(x<1 || y<1) return;
    if(k<=0) // answer is 1
    {
      if(S.size()<=0) S.push_back(1);
      return;
    }

    int64_t p1, p2;
    long double kprime;

    kprime=find(x,y,k,p1,p2);

    S.push_back(p2);
    branch(x/p2,p2, kprime, S);
  }

  stack primedivisors;

  void rsi(long double x, int64_t y, long double r)
  {
    stack S;
    primedivisors.clear();
    p.find(y); // get primes up to y
    long double k=r*ht.psi(x,y);
    branch(x,y,k,S);
cout << "[" << floorl(k) << "] ";
    primedivisors=S;
  }

};

#endif
