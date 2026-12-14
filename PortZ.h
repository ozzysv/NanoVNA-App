#ifndef NanoVNA_PortZH
#define NanoVNA_PortZH

// Display-only reflection reference. The stored reference is always 50 ohms.
#include <math.h>
#include <float.h>
namespace PortZ {
inline bool valid(double z) { return z >= 1.0 && z <= 10000.0; }
inline bool finite(double x) { return x >= -DBL_MAX && x <= DBL_MAX; }
struct Pair { double re, im; Pair(double r, double i):re(r),im(i) {} };
inline Pair convert(double re, double im, double from, double to) {
    if(from == to || !valid(from) || !valid(to) || !finite(re) || !finite(im))
        return Pair(re,im);
    // Equivalent to Z = from*(1+Gamma)/(1-Gamma), then Gamma(to).
    // Direct Mobius transform avoids division by zero for open circuits.
    const double k=(from-to)/(from+to);
    const double nr=re+k, ni=im, dr=1.0+k*re, di=k*im;
    const double d=dr*dr+di*di;
    // A pole is possible only for non-passive/invalid data. Keep plotting finite.
    if(d==0.0) return Pair(1e6,0.0);
    const double r=(nr*dr+ni*di)/d, i=(ni*dr-nr*di)/d;
    if(!finite(r) || !finite(i)) return Pair(1e6,0.0);
    // Limit only near-singular, non-passive measurements to a finite plot value.
    const double peak=fabs(r)>fabs(i)?fabs(r):fabs(i);
    if(peak>1e6) return Pair(r*(1e6/peak),i*(1e6/peak));
    return Pair(r,i);
}
template<class C> inline C reflection(const C& raw,double to) {
    if(to==50.0 || !valid(to)) return raw;
    const Pair p=convert(raw.real(),raw.imag(),50.0,to);
    return C(p.re,p.im);
}
template<class C> inline C to50(const C& display,double from) {
    if(from==50.0 || !valid(from)) return display;
    const Pair p=convert(display.real(),display.imag(),from,50.0);
    return C(p.re,p.im);
}
// Finite plotting floor for a perfect match (log(0) is minus infinity).
inline double logMag(double re,double im) {
    const double p=re*re+im*im;
    if(p<=1e-20) return -200.0;
    return 10.0*log10(p);
}
}
#endif
