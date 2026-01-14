#include<iostream>
#include"ht.h"

int main()
{
  HT ht;
  long double x,y;
  int i,j;
  cout << "Enter the exponent for a power of 2 for x: ";
  cin >> i;
  x=powl(2,i);
  for(j=1; j<=15; j++)
  {
    y = powl(2,j);
    cout << "psi("<< x <<","<< y <<") : "<<  ht(x,y) << endl;
  }
  return 0;
}
