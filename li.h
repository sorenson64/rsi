#ifndef _LI
#define _LI

// Functions for evaluating the logarithmic integral
// and exponential integral - used in zeta(s,y).

static long double E1(long double x) // assumes x>0
{  // uses approximation from Abramowitz & Stegun 5.1.55
  long double result;
  if(x>=10) // use 5.1.55
  {
    //long double a1=2.334733, a2=0.250621;
    //long double b1=3.330657, b2=1.681534;
    long double a1=4.03640, a2=1.15198;
    long double b1=5.03637, b2=4.19160;
    result=(1/(x*exp(x)))*(x*x+a1*x+a2)/(x*x+b1*x+b2);
  }
  else // use taylor series 5.1.11
  {
    const long double gamma=0.57721566490153286L;
    long double sum=-gamma-logl(x), tmp=1;
    for(int k=1; k<2*x*x+20; k++)
    {
      tmp *= -x/k;
      sum -= tmp/k;
    }
    result=sum;
  }
  return result;
}

static long double Ei(long double x)
{
  if(x<=0) return -E1(-x);
  const long double gamma=0.57721566490153286L;
  long double sum=gamma+logl(x), tmp=1;
  for(int k=1; k<2*x*x+20; k++)
  {
    tmp *= x/k;
    sum += tmp/k;
  }
  return sum;
}

#endif
