#include "../PortZ.h"
#include <cassert>
#include <cmath>
#include <complex>
#include <limits>
#include <cstdio>

static bool near(double a,double b,double e=1e-10) { return fabs(a-b)<e; }
static double swr(std::complex<double> g) { return (1+abs(g))/(1-abs(g)); }
int main() {
    typedef std::complex<double> C;
    const C z[] = {C(25,0), C(50,0), C(75,0), C(100,0), C(150,0), C(50,50), C(75,25)};
    const double refs[] = {1,25,50,75,100,150,200,300,450,600,10000};
    for (unsigned int i=0;i<sizeof(z)/sizeof(z[0]);++i) {
        const C raw=(z[i]-50.0)/(z[i]+50.0);
        for (unsigned int j=0;j<sizeof(refs)/sizeof(refs[0]);++j) {
            const double ref=refs[j];
            const C actual=PortZ::reflection(raw,ref);
            const C expected=(z[i]-ref)/(z[i]+ref);
            assert(abs(actual-expected)<1e-10);
            assert(abs(PortZ::to50(actual,ref)-raw)<1e-10);
            assert(near(swr(actual),swr(expected),1e-6));
            assert(abs(ref*(C(1)+actual)/(C(1)-actual)-z[i])<1e-7);
        }
        assert(PortZ::reflection(raw,50)==raw);
    }
    assert(near(swr(PortZ::reflection(C(0.2,0),50)),1.5));
    assert(near(swr(PortZ::reflection(C(0.2,0),75)),1.0));
    assert(near(swr(PortZ::reflection(C(0.2,0),100)),100.0/75.0));
    assert(near(-PortZ::logMag(0.2,0),13.979400086720375));
    assert(PortZ::logMag(0,0)==-200.0);
    for (unsigned int j=0;j<sizeof(refs)/sizeof(refs[0]);++j) {
        assert(abs(PortZ::reflection(C(1,0),refs[j])-C(1,0))<1e-10);
        assert(abs(PortZ::reflection(C(-1,0),refs[j])-C(-1,0))<1e-10);
    }
    assert(!PortZ::valid(0)); assert(!PortZ::valid(-1)); assert(!PortZ::valid(10001));
    assert(!PortZ::valid(std::numeric_limits<double>::quiet_NaN()));
    assert(!PortZ::valid(std::numeric_limits<double>::infinity()));
    assert(PortZ::valid(1)); assert(PortZ::valid(10000));
    assert(PortZ::reflection(C(0.2,0.3),0)==C(0.2,0.3));
    std::complex<float> matched=PortZ::reflection(std::complex<float>(0.2f,0),75);
    assert(abs(matched)<1e-7f);
    puts("Port-Z tests passed (identity, passive loads, round-trip, open/short, invalid reference, float match)");
}
