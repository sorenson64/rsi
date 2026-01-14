#ifndef _ALG1
#define _ALG1

#include <vector>
#include <iostream>
#include <cstdint>
#include "smallprimes.h"

using namespace std;

class alg1
{
  public:

  typedef vector<int64_t> stack;
  typedef vector<stack> slist;

  Smallprimes p;

  void enumerate(long double x, int64_t y, stack & S, slist & V)
  {
    if(x<1 || y<1) return;
    if(S.size()<=0)
    {
      stack oneStack; oneStack.push_back(1);
      V.push_back(oneStack);
    }
    else
      V.push_back(S);

    for(int i=0; i<p.length() && p[i]<=y; i++)
    {
      S.push_back(p[i]);
      enumerate(x/p[i],p[i],S,V);
      S.pop_back();
    }
  }

  stack primedivisors;

  void rsi(long double x, int64_t y, long double r)
  {
    stack S;
    slist V;
    primedivisors.clear();
    p.find(y); // get primes up to y
    enumerate(x,y,S,V);
    int64_t k=int64_t(r*V.size());
cout << "[" << k << "] ";
    primedivisors=V[k];
  }

};

#endif
