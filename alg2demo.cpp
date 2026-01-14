#include <iostream>
#include "alg1.h"
#include "alg2.h"

int main()
{
  long double x;
  int64_t y;
  alg1 A1;
  alg2 A2;

  cin >> x >> y;

  long double r;

cin >> r;
cout << "x=" << x << " y=" << y << " r="<<r<<endl;
 // for(r=0; r<1; r+=0.005)
  {
    long double n=1;
/*
    A1.primedivisors.clear();
    A1.rsi(x,y,r);
    while(A1.primedivisors.size()>0)
    {
      n *= A1.primedivisors.back();
      cout << A1.primedivisors.back() << " ";
      A1.primedivisors.pop_back();
    }
    cout << " = " << n << " (1)" << endl;
*/

    A2.primedivisors.clear();
    n=1;
    A2.rsi(x,y,r);
    while(A2.primedivisors.size()>0)
    {
      n *= A2.primedivisors.back();
      cout << A2.primedivisors.back() << " ";
      A2.primedivisors.pop_back();
    }
    cout << " = " << n << " (2)" << endl;
  }

  return 0;
}
