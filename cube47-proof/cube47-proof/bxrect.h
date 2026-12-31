#pragma once
#include <algorithm>
#include <array>
#include <bit>
#include <cassert>
#include <numeric>
#include <set>
#include <vector>
#include <utility>

// Enumerate 2:1 rectangles tiled by squares smaller than the short side,
// where t+q<=16 (q is the number of interior squares).
namespace first_face_detail {
using Tile = std::array<int,3>;
using Face = std::vector<Tile>;

inline Face canonical(int n, const Face& tiles) {
    Face best=tiles, a=tiles;
    for(int d=0;d<4;d++){
        for(int i=0;i<(int)tiles.size();i++){
            auto [x,y,s]=tiles[i];
            if(d&1) x=2*n-x-s;
            if(d&2) y=n-y-s;
            if(d&4) std::swap(x,y);
            a[i]={x,y,s};
        }
        std::sort(a.begin(),a.end());
        if(a<best) best=a;
    }
    return best;
}

template<class F> struct Enumerator {
    F &emit;
    std::set<Face> seen;
    int nunit,t,q,m,top;                    // levels 0 through top=m+1
    int graph[11][11]{};              // number of tiles from level i to j
    int bottomMax,topMin,spare,shared,current;
    int y[11], left[11], right[11];
    Face out;
    explicit Enumerator(F &f):emit(f){}

    // The left and right edge tiles are already present. In each open
    // horizontal strip the uncovered region is [left[i],right[i]].
    void fill(int remaining) {
        int i=-1;
        for(int k=0;k<top;k++) if(left[k]<right[k] && (i<0 || left[k]<left[i])) i=k;
        if(i<0) {
            if(remaining) return;
            Face fst=out;
                if(y[top]==2*nunit)for(auto &p:fst)std::swap(p[0],p[1]);
            for(auto p:fst)if(p[2]>=nunit)return;
            Face key=canonical(nunit,fst);
            if(seen.insert(key).second) emit(nunit,std::as_const(key));
            return;
        }
        if(!remaining) return;
        int x=left[i],limit=2*nunit;
        for(int j=i+1;j<=top;j++) {
            if(left[j-1]!=x) break;
            limit=std::min(limit,right[j-1]);
            int s=y[j]-y[i];
            if(x+s>limit) break;
            if(!graph[i][j]) continue;
            graph[i][j]--;
            out.push_back({x,y[i],s});
            for(int k=i;k<j;k++) left[k]=x+s;
            fill(remaining-1);
            for(int k=i;k<j;k++) left[k]=x;
            out.pop_back();
            graph[i][j]++;
        }
    }
    void solve(int l,int r){
        switch(m){
            case 1: compute<1>(l,r); break;
            case 2: compute<2>(l,r); break;
            case 3: compute<3>(l,r); break;
            case 4: compute<4>(l,r); break;
            case 5: compute<5>(l,r); break;
            case 6: compute<6>(l,r); break;
            case 7: compute<7>(l,r); break;
            case 8: compute<8>(l,r); break;
            case 9: compute<9>(l,r); break;
        }
    }
    template<int M> void compute(int l,int r) {
        constexpr int m=M,top=M+1;
        // A is the internal Laplacian.  The last column is the right-hand
        // side for boundary voltages 0 and 1.  Bareiss elimination is exact.
        long long a[11][11]{};
        for(int i=1;i<=m;i++) {
            a[i][i]=graph[0][i]+graph[i][top];
            a[i][top]=graph[i][top];
            for(int j=1;j<i;j++) {
                int c=graph[j][i];
                a[i][j]=a[j][i]=-c;
                a[i][i]+=c; a[j][j]+=c;
            }
        }
        long long prev=1;
        for(int i=1;i<m;i++){
            for(int j=i+1;j<=m;j++) for(int k=i+1;k<=top;k++)
                a[j][k]=(a[j][k]*a[i][i]-a[j][i]*a[i][k])/prev;
            prev=a[i][i];
        }
        int n=int(a[m][m]);
        y[0]=0; y[top]=n;
        int g=n,total=0;
        for(int i=m;i>=1;i--) {
            long long z=n*a[i][top];
            for(int j=i+1;j<=m;j++) z-=a[i][j]*y[j];
            y[i]=int(z/a[i][i]);
            if(y[i]<=0 || y[i]>=y[i+1]) return;
            total+=graph[0][i]*y[i];
            g=std::gcd(g,y[i]);
        }
        if(total!=2*n && 2*total!=n) return;
        for(int i=1;i<=top;i++) y[i]/=g;
        n=total/g;nunit=std::min(n,y[top]);
        out.clear();
        for(int d=0;d<2;d++) {
            int mask=d?r:l;
            int i=0;
            for(int j=1;j<=top;j++) if(j==top || (mask&(1<<j))) {
                int s=y[j]-y[i];
                out.push_back({d?n-s:0,y[i],s});
                for(int k=i;k<j;k++) (d?right[k]:left[k])=d?n-s:s;
                i=j;
            }
        }
        for(int k=0;k<top;k++) if(left[k]>right[k]) return;
        adjust(l,-1); adjust(r,-1);
        fill(t-int(out.size()));
        adjust(l,1); adjust(r,1);
    }
    void adjust(int mask,int delta) {
        int i=0;
        for(int j=1;j<=top;j++) if(j==top || (mask&(1<<j))) {
            graph[i][j]+=delta;
            i=j;
        }
    }
    // Remaining top tiles, sorted by lower endpoint.  The first added
    // top tile spans the most shared levels.
    void ends(int l,int r,int k,int lo){
        if(!k){solve(l,r);return;}
        for(int i=lo;i<=m;i++) {
            if(std::popcount(unsigned(current | (shared&~((2<<i)-1))))>spare) continue;
            int &e=graph[i][top];
            e++;
            ends(l,r,k-1,i);
            e--;
        }
    }
    // Internal tiles form a multiset of arcs between internal levels.
    void inner(int l,int r,int rem,int from,int to,int needIn,int needOut,int k,int blocks){
        if(rem){
            for(int i=from;i<m;i++)
                for(int j=(i==from?to:i+1);j<=m;j++){
                    int ex=blocks|(((1<<j)-(2<<i))&shared);
                    if(std::popcount(unsigned(ex))>spare)break;
                    graph[i][j]++;
                    inner(l,r,rem-1,i,j,needIn&~(1<<j),needOut&~(1<<i),k,ex);
                    graph[i][j]--;
                }
            return;
        }
        // Each internal level requires an incoming and outgoing arc.
        // Add the missing ones before enumerating the optional arcs.
        k-=std::popcount(unsigned(needIn))+std::popcount(unsigned(needOut));
        if(k<0) return;
        int low=std::max(bottomMax,int(std::bit_width(unsigned(needIn)))-1);
        int high=std::min(topMin,std::countr_zero(unsigned(needOut)));
        
        int ex=blocks|(shared&((1<<low)-1))|(shared&~((2<<high)-1));
        if(std::popcount(unsigned(ex))>spare)return;
        current=ex;
        for(int j=1;j<=m;j++) {
            if(needIn&(1<<j)) graph[0][j]++;
            if(needOut&(1<<j)) graph[j][top]++;
        }
        for(int b=0;b<=k;b++){
            // The two sides have no relative order constraint for a 2:1 face.
            extras(l,r,b,k-b,1,low,m);
        }
        for(int j=1;j<=m;j++) {
            if(needIn&(1<<j)) graph[0][j]--;
            if(needOut&(1<<j)) graph[j][top]--;
        }
    }
    void extras(int l,int r,int b,int u,int lo,int low,int high) {
        if(!b){
            int save=current;
            current|=shared&((1<<lo)-1);
            if(std::popcount(unsigned(current))<=spare)ends(l,r,u,1);
            current=save;return;
        }
        for(int i=lo;i<=high;i++) {
            graph[0][i]++;
            extras(l,r,b-1,u,i,low,high);
            graph[0][i]--;
        }
    }
    void run() {
        out.reserve(19);
        for(t=4;t<=LIMIT;t++) for(q=std::max(0,LOW-t);q<=std::min(t-4,LIMIT-t);q++)
        for(m=1;m<=(t-1)/2;m++) {
            top=m+1;
            int mask=(1<<top)-2;
            for(int l=2;l<=mask;l+=2) for(int r=2;r<=l;r+=2){
                int k=t-q-2-std::popcount(unsigned(l))-std::popcount(unsigned(r));
                int missing=mask&~(l|r);
                if(k<0 || k+2*q<2*std::popcount(unsigned(missing))) continue;
                // Compute the levels spanned by a corner square.
                bottomMax=std::max(std::countr_zero(unsigned(l)),std::countr_zero(unsigned(r)));
                topMin=int(std::min(std::bit_width(unsigned(l)),std::bit_width(unsigned(r))))-1;
                
                int rl=0,rr=0;
                for(int j=1;j<=m;j++){if(l&(1<<j))rl|=1<<(m+1-j);if(r&(1<<j))rr|=1<<(m+1-j);}
                if(std::make_pair(l,r)>std::make_pair(std::max(rl,rr),std::min(rl,rr)))continue;
                // Choose an orientation with at most floor((t-1)/2)
                // horizontal internal segments. A level touching both
                // edges and spanned by a tile uses at least two segments.
                spare=(t-1)/2-m;shared=l&r;
                int initial=shared&(((1<<bottomMax)-1)|~((2<<topMin)-1));
                if(std::popcount(unsigned(initial))>spare)continue;
                adjust(l,1); adjust(r,1);
                inner(l,r,q,1,2,missing,missing,k,initial);
                adjust(l,-1); adjust(r,-1);
            }
            std::cerr<<t<<" "<<q<<" "<<m<<" "<<seen.size()<<" "<<(clock()/1.e6)<<std::endl;
        }
    }
};
}
template<class F> void first(F f) {
    first_face_detail::Enumerator<F>(f).run();
}
