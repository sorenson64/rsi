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
  public:

  typedef vector<int64_t> stack;
  typedef vector<stack> slist;

  Smallprimes p;
  HT ht;

  private:

  inline long double g(long double t, long double x, int64_t k)
  {
    return t - logl(t)*(ht.psi(x,t)-(k+1))/ht.psi(x/t,t);
  }

  //int64_t find(long double x, int64_t y, int64_t k, int64_t &p1, int64_t&p2)
  long double find(long double x, int64_t y, long double k, int64_t &p1, int64_t&p2)
  {
    if(x<y) y=x; // who'd a figured?
    // handle p2=2
    if(k+1 <= logl(x)/logl(2)+1) 
      { p1=1; p2=2; return k-1; }

    if(k+1 <= ht.psi(x,3))
      { p1=2; p2=3; return k-int64_t(logl(x)/logl(2)+1); }

    long double  t=y/2;  // starter value
    long double tprev=0;

cout << "  t = y/2 = "<<t<<endl;
    while(abs(t-tprev)>=logl(t)) // Newton's method
      { tprev=t; t=g(t,x,k); 
cout << "  t = "<<t<< " Psi(x,t)="<<ht.psi(x,t) << endl;
      }
    if(t>y) t=y;

    int64_t i=2, iprev=-10;

    while(abs(i-iprev)>=5)
    {
      iprev=i;
      i=i+(t-p[i])/logl(t);
      if(i>=p.length()) i=p.length()-1;
    }

    while(p[i]<t && i+2<p.length()) i++;
    while(p[i]>=t) i--;
    if(i+1<p.length())
      { p1=p[i]; p2=p[i+1]; }
    else
      { i--; p1=p[i]; p2=p[i+1]; }
    while(p2>y) { i--; p2=p1; p1=p[i]; }

    // make sure p1 isn't too bit
    while(ht.psi(x,p1)>k)
      { p2=p1; p1=p[--i]; }

cout << "  p1 = "<<p1<<"  p2 = "<<p2<<endl;
    return k-ht.psi(x,p1);
  }

  public:

  void branch(long double x, int64_t y, long double k, stack & S)
  {
cout << " Branch: x="<<x<<" y="<<y<<" k="<<k<<endl;
cout << "         stack=";
for(int i=0; i<S.size(); i++) cout << S[i] << " " ;
cout << endl;
    if(x<1 || y<1) return;
    if(k<=0) // answer is 1
    {
      if(S.size()<=0) S.push_back(1);
      return;
    }

    int64_t p1, p2; //, kprime;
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
    //int64_t k=int64_t(r*ht.psi(x,y));
    long double k=(r*ht.psi(x,y));
    branch(x,y,k,S);
cout << "[" << k << "] ";
    primedivisors=S;
  }

};

#endif
