// This tests the include file rho.h;
// Here are the exact values, to 5 digits, of several values of rho(u):
//
//  rho(1) = 0.30685
//  rho(2) = 0.048608
//  rho(5) = 0.00035472
//  rho(10) = 2.77017 e-11
//  rho(100) = 1.00059 e-229


#include<iostream>
#include<iomanip>
#include"rho.h"

using namespace std;

int main()
{
  for(int u=1; u<=30; u++)
    cout << "rho("<< u << ")=" << setprecision(8) << rho(u) << endl;
  return 0;
}
