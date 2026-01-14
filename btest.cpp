#include <iostream>
#include "buchstab.h"

using namespace std;

int main()
{
  int64_t x=1024*1024,y;
  int ylog[]={ 1, 3, 6, 10 };
  int xlog[]={20,25,30,35,40};
  int i,j;
  for(j=0; j<4; j++)
  {
  y=(1<<ylog[j]);
  x=1024*1024;
  for(i=0; i<5; i++)
  {
    //cout << "Enter x,y: ";
    //cin >> x >> y;
    cout << "psi("<<x<<","<<y<<")="<< buchstab(x,y) << endl;
    x=x*(1<<5);
  }
  }
  return 0;
}
