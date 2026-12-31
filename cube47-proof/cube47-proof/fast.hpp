#pragma once
#include <algorithm>
#include <array>
#include <cassert>
#include <numeric>
#include <vector>
#include <utility>

namespace planar_exact {
using I=long long;
using Big=__int128_t;
using P=std::array<I,4>;
using T=std::array<I,3>;
using Span=std::pair<I,I>;
using Row=std::vector<Span>;
constexpr int K=30,N=2*K+1;

inline Row coverage(const std::vector<P>& rects,I yy) {
    Row a,b;
    for(auto [x,y,X,Y]:rects) if(y<=yy && yy<Y) a.emplace_back(x,X);
    std::sort(a.begin(),a.end());
    for(auto [l,r]:a) {
        if(!b.empty() && l<=b.back().second) b.back().second=std::max(r,b.back().second);
        else b.emplace_back(l,r);
    }
    return b;
}
inline int exposed(const Row& a, const Row& b) {
    int n=0;
    for(auto [l,r]:a) {
        bool contained=false;
        for(auto [L,R]:b) if(L<=l && r<=R) contained=true;
        n+=!contained;
    }
    return n;
}
inline Row common(const Row& a,const Row& b){
    Row c;
    for(auto [l,r]:a) for(auto [L,R]:b)
        if(std::max(l,L)<std::min(r,R)) c.emplace_back(std::max(l,L),std::min(r,R));
    return c;
}
struct Region {
    std::vector<I> fixed;
    std::vector<Row> spans;
    std::vector<int> begins,ends;
    std::vector<I> widths;
    int starts=0,stops=0;
    Region(std::vector<P> rects,bool flip) {
        std::vector<I> ys;
        for(auto &p:rects) {
            if(flip){std::swap(p[0],p[1]);std::swap(p[2],p[3]);}
            ys.push_back(p[1]);ys.push_back(p[3]);
        }
        std::sort(ys.begin(),ys.end());
        ys.erase(std::unique(ys.begin(),ys.end()),ys.end());
        Row prev;
        for(I a:ys){
            auto cur=coverage(rects,a);
            if(cur==prev)continue;
            fixed.push_back(a);
            spans.push_back(cur);
            starts+=begins.emplace_back(exposed(cur,prev));
            stops+=ends.emplace_back(exposed(prev,cur));
            I w=0;
            for(auto [l,r]:cur)w+=r-l;
            widths.push_back(w);
            prev=std::move(cur);
        }
    }
};

template<class F> struct Tiler {
    const Region& reg;
    int k;
    F& emit;
    bool flip;
    int m,top,base[N],id[N],beg[N],end[N],more[N];
    int arc[N][N]{},u[K],v[K],count[N]{},head[N];
    int strictmin[N][N],strictmax[N][N];
    I lower[N],upper[N],minlen[N][N],maxlen[N][N],y[N],scale;
    I xl[N][K],xr[N][K];
    std::vector<T> result;
    Tiler(const Region& r,int num,F& f,bool swap):reg(r),k(num),emit(f),flip(swap){
        result.reserve(k);
    }
    void fill(int left){
        int i=-1;I x=0;
        for(int a=0;a<top;a++){
            int h=head[a];
            if(h<(int)reg.spans[base[a]].size() && (i<0||xl[a][h]<x)){
                x=xl[a][h];i=a;
            }
        }
        if(i<0){
            if(!left)emit(scale,std::as_const(result));
            return;
        }
        if(!left) return;
        I limit=0;
        int old[N];
        for(int j=i+1;j<=top;j++){
            int a=j-1,h=head[a];
            if(h>=(int)reg.spans[base[a]].size() || xl[a][h]!=x)break;
            old[a]=h;
            limit=a==i?xr[a][h]:std::min(limit,xr[a][h]);
            I s=y[j]-y[i];
            if(x+s>limit)break;
            if(!arc[i][j])continue;
            arc[i][j]--;
            result.push_back(flip?T{y[i],x,s}:T{x,y[i],s});
            for(int z=i;z<j;z++){
                int h=old[z];
                xl[z][h]=x+s;
                if(x+s==xr[z][h])head[z]++;
            }
            fill(left-1);
            for(int z=i;z<j;z++){
                head[z]=old[z];xl[z][old[z]]=x;
            }
            result.pop_back();
            arc[i][j]++;
        }
    }
    void solve(){
        // Unknown levels have no external boundary at their height.
        // Kirchhoff's equations therefore have the Dirichlet Laplacian
        // on these levels as the coefficient matrix.
        Big a[K/2+1][K/2+1];
        for(int i=0;i<m;i++)std::fill(a[i],a[i]+m+1,Big(0));
        for(int p=0;p<k;p++){
            for(int d=0;d<2;d++){
                int i=d?u[p]:v[p],j=d?v[p]:u[p];
                if(id[i]<0)continue;
                a[id[i]][id[i]]++;
                if(id[j]>=0)a[id[i]][id[j]]--;
                else a[id[i]][m]+=lower[j];
            }
        }
        Big prev=1;
        for(int i=0;i<m-1;i++){
            for(int j=i+1;j<m;j++)for(int h=i+1;h<=m;h++)
                a[j][h]=(a[j][h]*a[i][i]-a[j][i]*a[i][h])/prev;
            prev=a[i][i];
        }
        scale=m?I(a[m-1][m-1]):1;
        Big values[K/2+1];
        I g=scale;
        for(int i=m-1;i>=0;i--){
            Big z=scale*a[i][m];
            for(int j=i+1;j<m;j++)z-=a[i][j]*values[j];
            values[i]=z/a[i][i];
            g=std::gcd(g,I(values[i]%scale));
        }
        scale/=g;
        for(int i=0;i<=top;i++){
            y[i]=id[i]<0?lower[i]*scale:I(values[id[i]]/g);
            if(i && y[i]<=y[i-1])return;
        }
        I diff[N]{};
        for(int p=0;p<k;p++){
            I s=y[v[p]]-y[u[p]];
            diff[u[p]]+=s;diff[v[p]]-=s;
        }
        I active=0;
        for(int i=0;i<top;i++){
            active+=diff[i];
            if(active!=reg.widths[base[i]]*scale)return;
            head[i]=0;
            int h=0;
            for(auto [l,r]:reg.spans[base[i]]){
                xl[i][h]=l*scale;xr[i][h++]=r*scale;
            }
        }
        fill(k);
    }
    // Choose the nondecreasing upper endpoints of the arcs from i.
    // 'due' is the number of outstanding compulsory incoming arcs.
    void row(int i,int j0,int left,int need,int due,int active,I low,I high,int cl,int ch){
        I w=reg.widths[base[i]];
        if(!need && (low<w || (low==w && cl==0)) && (w<high || (w==high && ch==0)) && active>=(int)reg.spans[base[i]].size()){
            if(i+1==top){
                if(!left && !due)solve();
            }else if(end[i+1]<=0){
                int n=active-count[i+1];
                I a=low,b=high;int gl=cl,gh=ch;
                for(int j=0;j<=i;j++)if(arc[j][i+1]){
                    gl-=arc[j][i+1]*strictmin[j][i+1];gh-=arc[j][i+1]*strictmax[j][i+1];
                    a-=arc[j][i+1]*minlen[j][i+1];b-=arc[j][i+1]*maxlen[j][i+1];
                }
                row(i+1,i+2,left,beg[i+1],due,n,a,b,gl,gh);
            }
        }
        if(left<=more[i])return;
        for(int j=j0;j<=top;j++){
            if(!maxlen[i][j])break;
            if(low+minlen[i][j]>w)break;
            if(low+minlen[i][j]==w && (cl||strictmin[i][j]))continue;
            if(left==due && end[j]<=0)continue;
            u[k-left]=i;v[k-left]=j;
            arc[i][j]++;count[j]++;
            int d=end[j]>0;
            end[j]--;
            row(i,j,left-1,std::max(0,need-1),due-d,active+1,
                low+minlen[i][j],high+maxlen[i][j],cl+strictmin[i][j],ch+strictmax[i][j]);
            end[j]++;arc[i][j]--;count[j]--;
        }
    }
    void pattern(){
        int n=0;
        for(int i=top;i>=0;i--){
            int a=base[i];
            beg[i]=id[i]<0?reg.begins[a]:1;
            end[i]=id[i]<0?reg.ends[a]:1;
            more[i]=n;n+=beg[i];
            lower[i]=reg.fixed[a];
            upper[i]=reg.fixed[a+(id[i]>=0)];
        }
        for(int i=0;i<top;i++){
            Row h=reg.spans[base[i]];
            for(int j=i+1;j<=top;j++){
                if(base[j-1]!=base[i] && id[j-1]<0) h=common(h,reg.spans[base[j-1]]);
                I cap=0;
                for(auto [a,b]:h)cap=std::max(cap,b-a);
                I lo=std::max(I(0),lower[j]-upper[i]);
                minlen[i][j]=lo;
                strictmin[i][j]=(id[i]>=0 || id[j]>=0);
                strictmax[i][j]=strictmin[i][j] && cap>=upper[j]-lower[i];
                maxlen[i][j]=std::min(cap,upper[j]-lower[i]);
                if(cap<lo || (cap==lo && (id[i]>=0 || id[j]>=0))) maxlen[i][j]=0;
                if(!maxlen[i][j])break;
            }
        }
        row(0,1,k,beg[0],reg.stops+m,0,0,0,0,0);
    }
    void levels(int a,int b){
        int i=a+b;
        if(i==top){base[i]=a;id[i]=-1;pattern();return;}
        if(a+1<(int)reg.fixed.size()){
            base[i]=a;id[i]=-1;levels(a+1,b);
        }
        if(a && b<m){
            base[i]=a-1;id[i]=b;levels(a,b+1);
        }
    }
    void run(int cap){
        int bound=std::min(cap,k-std::max(reg.starts,reg.stops));
        for(m=0;m<=bound;m++){
            top=int(reg.fixed.size())+m-1;
            levels(0,0);
        }
    }
};
}

namespace planar_exact {
// Count convex and reentrant corners.  A point contact represents two
// convex corners. At least one internal seam ends at each reentrant corner.
inline int freeLines(const Region& reg,int k){
    int convex=0;
    std::vector<std::array<I,4>> reflex;
    Row empty;
    for(unsigned i=0;i<reg.fixed.size();i++){
        const auto& a=i?reg.spans[i-1]:empty;
        const auto& b=reg.spans[i];
        for(int d=0;d<2;d++){
            const Row& c=d?a:b;
            const Row& e=d?b:a;
            for(auto [l,r]:c)for(int h=0;h<2;h++){
                I x=h?r:l;int type=1;
                for(auto [L,R]:e){
                    if(x==(h?R:L))type=0;
                    if(x>L && x<R)type=-1;
                }
                if(type==1)convex++;
                if(type==-1)reflex.push_back({x,reg.fixed[i],h?-1:1,d?1:-1});
            }
        }
    }
    int R=int(reflex.size()),singles=0;
    for(auto [x,y,s,t]:reflex){
        int cnt=0;
        for(auto [X,Y,S,T]:reflex)
            cnt+=(x==X && t==-T && (Y-y)*t>0) || (y==Y && s==-S && (X-x)*s>0);
        singles+=cnt==0;
    }
    return k-(convex-R)/4-(R+singles+1)/2;
}
}
template<class F> void plane(const std::vector<std::array<long long,4>>& rects,int k,F f){
    using namespace planar_exact;
    assert(1<=k && k<=K && !rects.empty());
    Region a(rects,false),b(rects,true);
    if(std::max({a.starts,a.stops,b.starts,b.stops})>k)return;
    for(const auto* r:{&a,&b})for(auto& row:r->spans)if(row.size()>unsigned(k))return;
    int budget=freeLines(a,k);
    if (budget<0)return;
    int ca=budget/2,cb=budget-1-ca;
    if(a.fixed.size()>b.fixed.size())std::swap(ca,cb);
    Tiler<F>(a,k,f,false).run(ca);
    Tiler<F>(b,k,f,true).run(cb);
}
