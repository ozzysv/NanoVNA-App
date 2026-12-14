#include "../ImpedanceMagnitude.h"
#include "../PortZ.h"
#include <cassert>
#include <cmath>
#include <complex>
#include <limits>
#include <cstdio>

int main() {
    using namespace ImpedanceMagnitude;
    typedef std::complex<double> C;
    const C loads[] = {C(0,0), C(25,0), C(50,0), C(75,0), C(100,0), C(150,0), C(30,40), C(30,-40), C(0,100), C(50,50)};
    const double refs[] = {1,25,50,75,100,150,200,300,450,600,10000};
    const double ceiling=200000.0;
    for (unsigned i=0;i<sizeof(loads)/sizeof(loads[0]);++i) {
        const C g=(loads[i]-50.0)/(loads[i]+50.0);
        const Result z=fromS11((float)g.real(),(float)g.imag());
        assert(z.state==VALID);
        assert(fabs(z.ohms-abs(loads[i]))<1e-4);
        assert(!limited(z,ceiling));
        assert(fabs(plotValue(z,ceiling)-abs(loads[i]))<1e-4);
        for (unsigned j=0;j<sizeof(refs)/sizeof(refs[0]);++j) {
            // Port-Z renormalisation is display-only, and never modifies g.
            const C display=PortZ::reflection(g,refs[j]);
            assert(abs(refs[j]*(C(1)+display)/(C(1)-display)-loads[i])<1e-6);
            assert(fromS11((float)g.real(),(float)g.imag()).ohms==z.ohms);
        }
    }
    assert(fromS11(0.5f,0).ohms==150);
    assert(fabs(fromS11(-0.5f,0).ohms-50.0/3)<1e-12);
    assert(fromS11(0,0.5f).ohms==50);
    const Result open=fromS11(1,0);
    assert(open.state==OPEN && limited(open,ceiling) && plotValue(open,ceiling)==ceiling);
    const Result nearOpen=fromS11(0.99999f,0);
    assert(nearOpen.state==VALID && nearOpen.ohms>ceiling && plotValue(nearOpen,ceiling)==ceiling);
    const Result reactiveNearOpen=fromS11(1,1e-12f);
    assert(reactiveNearOpen.state==VALID && reactiveNearOpen.ohms>ceiling);
    assert(fromS11(-1,0).state==VALID && fromS11(-1,0).ohms==0);
    assert(fromS11(std::numeric_limits<float>::quiet_NaN(),0).state==INVALID);
    assert(fromS11(0,std::numeric_limits<float>::infinity()).state==INVALID);
    assert(fromS11(1,std::numeric_limits<float>::denorm_min()).state==VALID);
    assert(ImpedanceMagnitude::finite(fromS11(1,std::numeric_limits<float>::denorm_min()).ohms));
    puts("Impedance magnitude tests passed (complex loads, phase, Port-Z, open/short, overrange, invalid values)");
}
