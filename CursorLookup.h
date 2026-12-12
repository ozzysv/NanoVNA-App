#ifndef CursorLookupH
#define CursorLookupH
#include <cstddef>
#include <cfloat>
namespace CursorLookup {
inline bool finite(double v) { return v >= -DBL_MAX && v <= DBL_MAX; }
// Points and levels share the same indices. Never clamp outside the measured span.
template<class Points, class Frequency>
int nearest(const Points &points, std::size_t count, Frequency hz)
{
    if(count > points.size()) count=points.size();
    while(count && points[count-1].Hz<=0) --count;
    if(!count || hz<=0 || points[0].Hz<=0 || hz<points[0].Hz || hz>points[count-1].Hz) return -1;
    // Binary search on ascending frequencies (validated import / instrument sweep).
    std::size_t lo=0, hi=count;
    while(lo<hi) {
        std::size_t mid=lo+(hi-lo)/2;
        if(points[mid].Hz<=0) return -1;
        if(points[mid].Hz<hz) lo=mid+1; else hi=mid;
    }
    if(lo>=count || points[lo].Hz<=0) return -1;
    if(points[lo].Hz==hz) return (int)lo;
    if(!lo || points[lo-1].Hz<=0 || points[lo-1].Hz>=hz || points[lo].Hz<hz) return -1;
    return (hz-points[lo-1].Hz<=points[lo].Hz-hz)?(int)(lo-1):(int)lo;
}
}
#endif
