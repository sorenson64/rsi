#include <iostream>
#include "alg1.h"

int main()
{
  long double x;
  int64_t y;
  alg1 A1;

  cin >> x >> y;

  long double r;
  for(r=0; r<1; r+=0.005)
  {
    A1.primedivisors.clear();
    long double n=1;
    A1.rsi(x,y,r);
    while(A1.primedivisors.size()>0)
    {
      n *= A1.primedivisors.back();
      cout << A1.primedivisors.back() << " ";
      A1.primedivisors.pop_back();
    }
    cout << " = " << n << endl;
  }

  return 0;
}
