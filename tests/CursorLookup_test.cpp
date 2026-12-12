#include "../CursorLookup.h"
#include <vector>
#include <cassert>
#include <limits>
#include <cstdio>
struct P { long Hz; P(long v):Hz(v){} };
int main() {
 std::vector<P> a,b;
 for(long h=1000000;h<=4000000;h+=25000) a.push_back(P(h));
 for(long h=2000000;h<=6000000;h+=50000) b.push_back(P(h));
 assert(CursorLookup::nearest(a,a.size(),4225000L)==-1);
 assert(CursorLookup::nearest(b,b.size(),4225000L)==44);
 assert(CursorLookup::nearest(a,a.size(),4000000L)==120);
 assert(CursorLookup::nearest(a,a.size(),999999L)==-1);
 assert(CursorLookup::nearest(a,10,4000000L)==-1);
 assert(CursorLookup::nearest(a,99999,4000000L)==120);
 assert(CursorLookup::nearest(a,0,1000000L)==-1);
 a.push_back(P(0)); assert(CursorLookup::nearest(a,a.size(),4000000L)==120);
 std::vector<P> c; c.push_back(P(10)); assert(CursorLookup::nearest(c,1,10L)==0); assert(CursorLookup::nearest(c,1,11L)==-1);
 c.push_back(P(0)); c.push_back(P(30)); assert(CursorLookup::nearest(c,3,20L)==-1);
 assert(!CursorLookup::finite(std::numeric_limits<double>::quiet_NaN())); assert(!CursorLookup::finite(std::numeric_limits<double>::infinity())); assert(CursorLookup::finite(1.0));
 puts("CursorLookup tests passed");
}
