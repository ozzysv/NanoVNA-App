#include "../AutoFilter.h"
#include <assert.h>
#include <stdio.h>
using namespace AutoFilter;
static bool near(double a,double b) { return fabs(a-b)<1e-8; }
int main() {
 std::vector<Point> p;
 p.push_back(Point(1,-21)); p.push_back(Point(2,-5)); p.push_back(Point(3,-1)); p.push_back(Point(4,-5)); p.push_back(Point(5,-21));
 Result r=analyze(p,BPF,3,true); assert(r.valid&&r.left&&r.right&&near(r.f1,2.25)&&near(r.f2,3.75)&&near(r.target,-4));
 r=analyze(p,BPF,3,false); assert(r.left&&r.right&&near(r.f1,2.5)&&near(r.f2,3.5));
 r=analyze(p,BPF,20,true); assert(r.left&&r.right&&near(r.f1,1)&&near(r.f2,5));
 r=analyze(p,BPF,40,true); assert(!r.left&&!r.right);
 r=analyze(p,LPF,3,true); assert(!r.left&&r.right&&near(r.f2,3.75));
 r=analyze(p,HPF,3,true); assert(r.left&&!r.right&&near(r.f1,2.25));
 r=analyze(p,BPF,.5,false); assert(!r.left&&!r.right);
 p.clear(); p.push_back(Point(1,0)); p.push_back(Point(2,-6)); r=analyze(p,LPF,3,true); assert(r.right&&near(r.f2,1.5));
 p.clear(); p.push_back(Point(1,-6)); p.push_back(Point(2,0)); r=analyze(p,HPF,3,true); assert(r.left&&near(r.f1,1.5));
 p.push_back(Point(2,-4)); assert(!analyze(p,BPF,3,true).valid);
 p.clear(); p.push_back(Point(1,-1)); p.push_back(Point(2,-5)); p.push_back(Point(3,-41)); p.push_back(Point(4,-5)); p.push_back(Point(5,-1));
 r=analyze(p,BSF,3,true); assert(r.valid&&r.left&&r.right&&near(r.f1,1.75)&&near(r.f2,4.25)&&near(r.target,-4)&&near(r.notchHz,3)&&near(r.notchDb,-41));
 r=analyze(p,BSF,3,false); assert(r.left&&r.right&&near(r.f1,1.5)&&near(r.f2,4.5));
 r=analyze(p,BSF,20,true); assert(r.left&&r.right&&near(r.f1,2+16.0/36)&&near(r.f2,4-16.0/36));
 r=analyze(p,BSF,40,true); assert(!r.left&&!r.right);
 r=analyze(p,BSF,50,true); assert(!r.left&&!r.right);
 p.erase(p.begin(),p.begin()+2); r=analyze(p,BSF,3,true); assert(!r.left&&r.right);
 p.clear(); p.push_back(Point(1,-1)); p.push_back(Point(2,-1)); r=analyze(p,BSF,3,true); assert(!r.left&&!r.right);
 Cache cache; p.clear(); p.push_back(Point(1,-6));p.push_back(Point(2,0));
 r=cache.get(p,1,HPF,3,true);assert(r.left && near(r.f1,1.5) && cache.calculations==1);
 r=cache.get(p,1,HPF,3,true);assert(cache.calculations==1);
 p[0].db=-12;r=cache.get(p,1,HPF,3,true);assert(near(r.f1,1.75) && cache.calculations==2);
 cache.get(p,2,HPF,3,true);assert(cache.calculations==3);
 cache.get(p,2,HPF,6,true);assert(cache.calculations==4);
 cache.get(p,2,LPF,6,true);assert(cache.calculations==5);
 cache.get(p,2,LPF,6,false);assert(cache.calculations==6);
 p[0].hz=0.5;cache.get(p,2,LPF,6,false);assert(cache.calculations==7);
 puts("AutoFilter and cache tests passed");
}
