#pragma once
#include <array>
#include <vector>
#include <algorithm>
// Returns lower bounds on the total number of squares and those touching
// just this face of the global bounding box, and an upper bound on the number
// of squares whose side is the minimum width of the bounding box.
inline std::array<int,3> frontbound(const std::vector<std::array<long long,4>>& parts,
                                    long long x0,long long y0,long long x1,long long y1,
                                    long long depth) {
    using I=long long;
    using Wide=__int128_t;
    constexpr int N=48;
    constexpr I scale=1LL<<24;
    I x[N],y[N];
    if(parts.empty() || parts.size()>N/2 || x1-x0>(1LL<<35) || y1-y0>(1LL<<35))
        return {0,0,50};
    int t=0;
    for(auto r:parts){x[t]=r[0];y[t]=r[1];++t;x[t]=r[2];y[t]=r[3];++t;}
    std::sort(x,x+t);std::sort(y,y+t);
    int n=int(std::unique(x,x+t)-x)-1,m=int(std::unique(y,y+t)-y)-1;
    I w=std::min({x1-x0,y1-y0,depth});
    unsigned long long mask[N]={};
    for(auto r:parts) {
        int a=std::lower_bound(x,x+n+1,r[0])-x,b=std::lower_bound(x,x+n+1,r[2])-x;
        int c=std::lower_bound(y,y+m+1,r[1])-y,d=std::lower_bound(y,y+m+1,r[3])-y;
        for(int i=a;i<b;++i)mask[i]|=(1ULL<<d)-(1ULL<<c);
    }
    struct Cell{I s,left,right,bottom,top;};
    Cell data[N*N];
    for(int i=0;i<n;++i)for(int j=0;j<m;++j)data[i*m+j]={0,x[i],x[i+1],y[j],y[j+1]};
    // Each candidate square lies in a maximal rectangle.  If the rectangle
    // reaches part of the bounding box, remove a strip of its maximal square
    // size along that side. The remainder cannot be covered by a square
    // touching an additional face.
    for(int a=0;a<n;++a) {
        unsigned long long line=~0ULL;
        for(int b=a;b<n;++b) {
            line&=mask[b]; if(!line)break;
            auto active=line;
            while(active){
                int c=__builtin_ctzll(active),d=c+__builtin_ctzll(~(active>>c));
                auto run=(1ULL<<d)-(1ULL<<c);active^=run;
                if((a&&!(run&~mask[a-1]))||(b+1<n&&!(run&~mask[b+1])))continue;
                I s=std::min({x[b+1]-x[a],y[d]-y[c],depth});
                for(int i=a;i<=b;++i)for(int j=c;j<d;++j){
                    auto &u=data[i*m+j];
                    u.s=std::max(u.s,s);
                    if(x[a]==x0)u.left=std::max(u.left,x0+s);
                    if(x[b+1]==x1)u.right=std::min(u.right,x1-s);
                    if(y[c]==y0)u.bottom=std::max(u.bottom,y0+s);
                    if(y[d]==y1)u.top=std::min(u.top,y1-s);
                    if(s==depth)u.left=x1;
                }
            }
        }
    }
    Wide area=0,interior=0,span=0;
    for(int i=0;i<n;++i)for(int j=0;j<m;++j){
        auto &u=data[i*m+j];
        if(!u.s)continue;
        Wide a=Wide(x[i+1]-x[i])*(y[j+1]-y[j]);
        area+=a*scale/(Wide(u.s)*u.s);
        if(u.s==w)span+=a;
        if(u.right>u.left&&u.top>u.bottom)
            interior+=(Wide(u.right-u.left)*(u.top-u.bottom)*scale)/(Wide(u.s)*u.s);
    }
    return {int(std::min<Wide>(50,(area+scale-1)/scale)),int(std::min<Wide>(50,(interior+scale-1)/scale)),
       int(std::min<Wide>(50,span/(Wide(w)*w)))};
}
