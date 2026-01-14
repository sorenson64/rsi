#ifndef _UTIL
#define _UTIL
// util.h
//
// Some useful definitions and functions

const long double pi=3.14159265358979323846L;

inline long double min(long double a, long double b) { return (a>b?b:a); }
inline long double max(long double a, long double b) { return (a>b?a:b); }
inline long double sqr(long double a) { return (a*a); }

#endif
