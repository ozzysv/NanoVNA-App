#ifndef NanoVNA_ImpedanceMagnitudeH
#define NanoVNA_ImpedanceMagnitudeH

// Physical series impedance magnitude from the stored 50-ohm S11.
// Independent of the display reference (Port-Z) and trace normalisation.
#include <math.h>
#include <float.h>
namespace ImpedanceMagnitude {
enum State { VALID, OPEN, INVALID };
struct Result {
    State state;
    double ohms;
    Result(State s, double z):state(s),ohms(z) {}
};
inline bool finite(double x) { return x >= -DBL_MAX && x <= DBL_MAX; }
inline Result fromS11(float re, float im) {
    if (!finite(re) || !finite(im)) return Result(INVALID, 0.0);
    const double r = re, j = im;
    const double a = 1.0+r, b = 1.0-r;
    const double numerator = a*a+j*j;
    const double denominator = b*b+j*j;
    if (denominator == 0.0) return Result(OPEN, 0.0);
    // Double intermediates cover the full range of finite float samples.
    return Result(VALID, 50.0*sqrt(numerator/denominator));
}
inline bool limited(const Result& z, double ceiling) {
    return z.state == OPEN || (z.state == VALID && z.ohms > ceiling);
}
inline float plotValue(const Result& z, double ceiling) {
    return (float)(limited(z, ceiling) ? ceiling : z.ohms);
}
}
#endif
