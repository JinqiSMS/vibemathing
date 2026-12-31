#pragma once
#include <array>
#include <algorithm>
#include <bit>
#include <cstdint>
#include <vector>

// A rigorous lower bound for the number of cubes tiling an orthogonal region.
// The input consists of occupied boxes [x0,x1] x [y0,y1] x [z0,z1].
// Ignoring a case beyond an implementation limit never rejects a candidate.
inline long long capUnit;
namespace cube_bound_detail {
using L=long long;
using U=unsigned long long;
using Wide=__int128_t;
using Box=std::array<L,6>;
constexpr int M=62;
constexpr L scale=1<<20;

// Coordinates are compressed separately on each axis.  For a fixed atomic
// cell, D bounds the side of every cube meeting its interior.  Indeed, round
// the cube out to grid planes.  The resulting rectangular box is still in
// the region since the region is a union of full cells.  We compute D as
// the largest possible shortest edge of such a box.
struct Grid {
    L coord[3][M+1];
    int n[3], stride[3];
    U mask[M*M];
    L *cap;
    int K;
    void diameters() {
        int nx=n[0],ny=n[1],nz=n[2];
        std::fill_n(cap,nx*ny*nz,0LL);
        U band[M];
        for(int a=0;a<nx;++a) {
            std::fill_n(band,ny,~U(0));
            for(int b=a;b<nx;++b) {
                for(int j=0;j<ny;++j)band[j]&=mask[b*ny+j];
                for(int c=0;c<ny;++c) {
                    U base=~U(0),left= a ? ~U(0) : 0, right= b+1<nx ? ~U(0) : 0;
                    for(int d=c;d<ny;++d) {
                        base &= band[d];
                        if(!base)break;
                        if(a)left&=mask[(a-1)*ny+d];
                        if(b+1<nx)right&=mask[(b+1)*ny+d];
                        U down=c?band[c-1]:0, up=d+1<ny?band[d+1]:0;
                        if(!(base&~left)||!(base&~right)||!(base&~down)||!(base&~up))continue;
                        U active=base;
                        while(active) {
                            int lo=std::countr_zero(active);
                            int hi=lo+std::countr_one(active>>lo);
                            U run=(U(1)<<hi)-(U(1)<<lo);
                            active^=run;
                            // Only inclusion-maximal boxes are needed.
                            if(!(run&~left)||!(run&~right)||!(run&~down)||!(run&~up))continue;
                            L s=std::min({coord[0][b+1]-coord[0][a],coord[1][d+1]-coord[1][c],
                                          coord[2][hi]-coord[2][lo]});
                            for(int i=a;i<=b;++i)for(int j=c;j<=d;++j) {
                                L *row=cap+(i*ny+j)*nz;
                                for(int k=lo;k<hi;++k)row[k]=std::max(row[k],s);
                            }
                        }
                    }
                }
            }
        }
    }
    // A chord of length len split into intervals of lengths s_i contributes
    // sum(1/s_i^2) times its transverse area.  Integrating this expression
    // over the orthogonal projection counts each cube exactly once.
    template<class Int> L chord(L *e,L *d,int r,Int area) const {
        L len=e[r]-e[0], goal=K*scale+1;
        if(r==1) {
            L m=std::max((len+d[0]-1)/d[0],1+len/capUnit);
            if(m>K)return goal;
            Int v=area*m*m*m/(Int(len)*len);
            return v>=goal?goal:L(v);
        }
        // For each cap t, greedily cover every point with D <= t. Start
        // at the first uncovered such point x. An interval touching that
        // point from the right can reach at most x+D(x), and each later
        // run j restricts its endpoint to at most max(e[j], x+d[j]).
        // The greedy count bounds from below the number of lengths <= t.
        L levels[M], upper[48];
        for(int i=0;i<r;++i)levels[i]=d[i];
        std::sort(levels,levels+r);
        int m=0;
        for(int a=0;a<r;++a) {
            if(a && levels[a]==levels[a-1])continue;
            L t=levels[a],x=e[0];
            int q=0;
            for(int i=0;i<r;++i)if(d[i]<=t) {
                x=std::max(x,e[i]);
                while(x<e[i+1]) {
                    if(++q>K)return goal;
                    L y=x+d[i];
                    for(int j=i+1;j<r&&e[j]<y;++j)y=std::min(y,std::max(e[j],x+d[j]));
                    x=y;
                }
            }
            while(m<q)upper[m++]=t;
        }
        // The m shortest lengths have sum <= len, and the i-th length
        // is <= upper[i].  By convexity, make them equal except for
        // those capped below their mean.  Every division rounds down.
        while(m<=len/capUnit){if(m>=K)return goal;upper[m++]=capUnit;}
        L result=0;
        for(int i=0;i<m;++i) {
            L t=upper[i],q=m-i;
            bool equal=q*t>=len;
            Int add=equal ? area*q*q*q/(Int(len)*len) : area/(Int(t)*t);
            if(add>=goal-result)return goal;
            result+=L(add);
            if(equal)break;
            len-=t;
        }
        return result;
    }
    template<class Int> bool test() const {
        L target=K*scale;
        for(int a=0;a<n[0];++a)for(int b=0;b<n[1];++b) {
            Int area=Int(coord[0][a+1]-coord[0][a])*(coord[1][b+1]-coord[1][b])*scale;
            int p=a*stride[0]+b*stride[1];
            for(int i=0;i<n[2];) {
                L t=cap[p+i];
                int j=i+1;
                while(j<n[2]&&cap[p+j]==t)++j;
                if(t) {
                    Int val=area*(coord[2][j]-coord[2][i])/(Int(t)*t*t);
                    if(val>target)return true;
                    target-=L(val);
                }
                i=j;
            }
        }
        for(int axis=2;axis>=0;--axis) {
            int u=(axis+1)%3,v=(axis+2)%3;
            L amount=0,e[M+1],d[M];
            for(int a=0;a<n[u];++a)for(int b=0;b<n[v];++b) {
                Int area=Int(coord[u][a+1]-coord[u][a])*(coord[v][b+1]-coord[v][b])*scale;
                int p=a*stride[u]+b*stride[v],r=0;
                for(int j=0;j<=n[axis];++j,p+=stride[axis]) {
                    L t=j<n[axis]?cap[p]:0;
                    if(t) {
                        if(!r||t!=d[r-1]){e[r]=coord[axis][j];d[r++]=t;}
                    } else if(r) {
                        e[r]=coord[axis][j];
                        amount+=chord<Int>(e,d,r,area);
                        if(amount>K*scale)return true;
                        r=0;
                    }
                }
            }
        }
        return false;
    }
    bool run(const std::vector<Box>& boxes,int count) {
        if(count<0)return true;
        if(boxes.empty())return count!=0;
        if(count==0)return true;
        if(count>47||boxes.size()>256)return false;
        K=count;
        L work[512],width=0;
        for(int i=0;i<3;++i) {
            int p=0;
            for(auto &b:boxes){work[p++]=b[i];work[p++]=b[i+3];}
            std::sort(work,work+p);
            n[i]=int(std::unique(work,work+p)-work)-1;
            if(n[i]>M||n[i]<=0||Wide(work[n[i]])-work[0]>(1LL<<35))return false;
            for(int j=0;j<=n[i];++j)coord[i][j]=work[j];
            width=std::max(width,work[n[i]]-work[0]);
        }
        stride[0]=n[1]*n[2];stride[1]=n[2];stride[2]=1;
        static thread_local L cells[M*M*M];
        cap=cells;
        std::fill_n(mask,n[0]*n[1],U(0));
        for(auto &box:boxes) {
            int h[6];
            for(int j=0;j<6;++j) {
                int i=j%3;
                h[j]=int(std::lower_bound(coord[i],coord[i]+n[i]+1,box[j])-coord[i]);
            }
            U bits=(U(1)<<h[5])-(U(1)<<h[2]);
            for(int i=h[0];i<h[3];++i)for(int j=h[1];j<h[4];++j)mask[i*n[1]+j]|=bits;
        }
        for(int i=0;i<3;++i)for(int j=n[i];j>=0;--j)coord[i][j]-=coord[i][0];
        diameters();
        // All products are bounded by max(width^3, width^2 * 47^3)*scale.
        return width<=4096 ? test<L>() : test<Wide>();
    }
};
}
inline bool ruled(const std::vector<std::array<long long,6>>& boxes,int K) {
    cube_bound_detail::Grid g;
    return g.run(boxes,K);
}
