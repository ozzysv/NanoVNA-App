#ifndef AutoFilterH
#define AutoFilterH
#include <vector>
#include <math.h>
namespace AutoFilter {
enum Mode { Off=0, BPF=1, LPF=2, HPF=3, BSF=4 };
struct Point { double hz, db; Point(double f,double d):hz(f),db(d){} };
struct Result {
 bool valid, left, right; double peakHz, peakDb, notchHz, notchDb, target, f1, f2;
 Result():valid(false),left(false),right(false),peakHz(0),peakDb(0),notchHz(0),notchDb(0),target(0),f1(0),f2(0){}
};
inline bool finiteValue(double x) { return x==x && x>-1e100 && x<1e100; }
inline double crossing(const Point &a,const Point &b,double t) {
 if(a.db==b.db) return a.hz;
 return a.hz+(b.hz-a.hz)*(t-a.db)/(b.db-a.db);
}
inline Result analyze(const std::vector<Point>& p,int mode,double drop,bool relative) {
 Result r; if(p.size()<2 || mode<1 || mode>4 || !finiteValue(drop) || drop<=0) return r;
 unsigned int i, peak=0, notch=0;
 for(i=0;i<p.size();++i) {
  if(!finiteValue(p[i].hz)||!finiteValue(p[i].db)|| (i && p[i].hz<=p[i-1].hz)) return r;
  if(p[i].db>p[peak].db) peak=i;
  if(p[i].db<p[notch].db) notch=i;
 }
 r.valid=true; r.peakHz=p[peak].hz; r.peakDb=p[peak].db; r.target=(relative?r.peakDb:0)-drop;
 r.notchHz=p[notch].hz; r.notchDb=p[notch].db;
 if(mode==BSF) {
  // Use measured passband maximum as reference; search outward from deepest notch.
  if(r.target>r.peakDb || r.target<=r.notchDb) return r;
  for(i=notch;i>0;--i) {
   if(p[i-1].db>=r.target && p[i].db<=r.target && p[i-1].db>p[i].db) {r.left=true;r.f1=crossing(p[i-1],p[i],r.target);break;}
  }
  for(i=notch;i+1<p.size();++i) {
   if(p[i+1].db>=r.target && p[i].db<=r.target && p[i+1].db>p[i].db) {r.right=true;r.f2=crossing(p[i],p[i+1],r.target);break;}
  }
  return r;
 }
 if(r.target>r.peakDb) return r;
 if(mode!=LPF) for(i=peak;i>0;--i) {
  if(p[i-1].db<=r.target && p[i].db>=r.target && p[i-1].db<p[i].db) {r.left=true;r.f1=crossing(p[i-1],p[i],r.target);break;}
 }
 if(mode!=HPF) for(i=peak;i+1<p.size();++i) {
  if(p[i+1].db<=r.target && p[i].db>=r.target && p[i+1].db<p[i].db) {r.right=true;r.f2=crossing(p[i],p[i+1],r.target);break;}
 }
 return r;
}
struct Cache {
 std::vector<Point> samples;
 Result result;
 bool ready, relative;
 int source, mode;
 double depth;
 unsigned long calculations;
 Cache():ready(false),relative(false),source(-1),mode(0),depth(0),calculations(0){}
 Result get(const std::vector<Point>& p,int src,int m,double d,bool rel) {
  bool same=ready && source==src && mode==m && depth==d && relative==rel && samples.size()==p.size();
  if(same) for(unsigned int i=0;i<p.size();++i)
   if(samples[i].hz!=p[i].hz || samples[i].db!=p[i].db) {same=false;break;}
  if(!same) {result=analyze(p,m,d,rel);samples=p;source=src;mode=m;depth=d;relative=rel;ready=true;++calculations;}
  return result;
 }
};

}
#endif
