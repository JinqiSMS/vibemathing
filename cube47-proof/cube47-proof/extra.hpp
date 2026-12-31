#pragma once
#ifndef EXTRA_HAS_BOUNDS
#include "bounds.hpp"
#endif

#include <algorithm>
#include <array>
#include <cstdint>
#include <cmath>
#include <vector>

namespace extra_detail {
using I=long long;
using W=__int128_t;
using B=std::array<I,6>;
constexpr int M=16;
static constexpr I scale=(1LL<<20);
// Stronger bounds by integral of closure statistics for cross sections.
// Chord: A continuous segment of a line parallel to a coordinate axis.
struct Stat {
    int K;
    I area, cc;
    int m0,m1;
    I caps[2][50];
    void mark(int axis,I value,int count=1){
       for(int i=0;i<count;i++){
          int &k=axis?m1:m0;
          if(k>K)return;
          caps[axis][k++]=value;
       }
    }
    int nmarks=0;std::pair<I,I> mass[M*M];
    void add_mass(I cap,I value){
      for(int i=0;i<nmarks;i++)if(mass[i].first==cap){mass[i].second+=value;return;}
      mass[nmarks++]={cap,value};
    }
    I sum[5][2];  // 0: area/t^3 ; 1-2: chord costs (two directions)
    void add_chord(I *e,I *d,int r,int dim,I w){
        I len=e[r]-e[0];
        // Greedy lower bound on number of intervals under each threshold.
        I levels[M],upper[48];int m=0;
        if(r==1){
          m=std::min<I>(K+1,(len+d[0]-1)/d[0]);
          if(m>K){sum[dim][1]=scale*(K+1);return;}
          for(int a=0;a<m;a++)upper[a]=d[0];
        }else{
          for(int i=0;i<r;i++)levels[i]=d[i];
          std::sort(levels,levels+r);
          for(int i=0;i<r;i++)if(!i || levels[i]!=levels[i-1]){
              I t=levels[i];int q=0;I x=e[0];
              for(int h=0;h<r;h++)if(d[h]<=t){
                  x=std::max(x,e[h]);
                  while(x<e[h+1]){
                      if(++q>K){sum[dim][1]=scale*(K+1);return;}
                      I y=x+d[h];
                      for(int j=h+1;j<r&&e[j]<y;j++)y=std::min(y,std::max(e[j],x+d[j]));
                      x=y;
                  }
              }
              while(m<q)upper[m++]=t;
          }
        }
        for(int j=0;j<m;j++){
            I t=upper[j],q=m-j;bool span=q*t>=len;
            I mass=w*scale*(span?q:1LL);
            I a=span?q:1LL,b=span?len:t;
            sum[dim][0]+=mass*a*a/b/b;
            sum[dim][1]+=mass*a/b;
            if(span)break;
            len-=t;
        }
    }
    // Σ1/s >= sqrt(N³/area). Exact integer lower approximation via
    // tangent at a chosen positive rational r≈sqrt(area/N).
    I value(){
        I n=std::max({sum[0][1],sum[1][1],sum[2][1]});
        n=std::max<I>(std::max(m0,m1),(n+scale-1)/scale);
        if(n>K)return -1;
        if(!n)return 0;
        std::sort(caps[0],caps[0]+m0);std::sort(caps[1],caps[1]+m1);
        std::sort(mass,mass+nmarks);
        I limits[48];std::fill_n(limits,n,mass[nmarks-1].first);
        int lim=0; I demand=0;
        for(int i=0;i<nmarks;i++){
           demand+=mass[i].second;
           while(lim*scale<demand)limits[lim++]=mass[i].first;
        }
        for(int i=0;i<m0;i++)limits[i]=std::min(limits[i],caps[0][i]);
        for(int i=0;i<m1;i++)limits[i]=std::min(limits[i],caps[1][i]);
        I total=0;
        for(int i=0;i<n;i++){
           I q=n-i,t=limits[i];
           if(q*t*t<=area){total+=scale/t;area-=t*t;continue;}
           I x=std::max<I>(1,I(std::sqrt(double(area)/q)*4096));
           W v=(W(3*q)*x*x-W(area)*4096*4096)*scale*4096/(W(2)*x*x*x);
           total+=I(v);break;
        }
        return std::max({sum[0][0],sum[1][0],sum[2][0],total});
    }
};
struct Slice {
    cube_bound_detail::Grid &g;
    int K,R;
    int labels[M][M];I cell[M][M];
    static inline thread_local Stat stat[M*M];
    bool cut(int axis){
        int u=(axis+1)%3,v=(axis+2)%3;
        auto x=g.coord[u],y=g.coord[v],z=g.coord[axis];
        int nx=g.n[u],ny=g.n[v],nz=g.n[axis];
        I goal=K*scale;
        for(int k=0;k<nz;k++){
            R=0;
            for(int i=0;i<nx;i++)for(int j=0;j<ny;j++){
                cell[i][j]=g.cap[k*g.stride[axis]+i*g.stride[u]+j*g.stride[v]];
                labels[i][j]=-1;
            }
            for(int a=0;a<nx;a++)for(int b=0;b<ny;b++)if(cell[a][b]&&labels[a][b]<0){
                int ids[M*M],end=0;
                labels[a][b]=R;ids[end++]=a*M+b;
                Stat& st=stat[R];
                st.K=K;st.area=0;st.nmarks=st.m0=st.m1=0;
                for(int r=0;r<3;r++)st.sum[r][0]=st.sum[r][1]=0;
                for(int p=0;p<end;p++){
                    int i=ids[p]/M,j=ids[p]%M;
                    auto push=[&](int i,int j){if(i>=0&&i<nx&&j>=0&&j<ny&&labels[i][j]<0&&cell[i][j]){
                        labels[i][j]=R;ids[end++]=i*M+j;
                    }};
                    push(i-1,j);push(i+1,j);push(i,j-1);push(i,j+1);
                    I area=(x[i+1]-x[i])*(y[j+1]-y[j]);
                    st.area+=area;
                    I s=cell[i][j];
                    st.sum[0][0]+=area*scale/s/s/s;
                    st.sum[0][1]+=area*scale/s/s;
                    st.add_mass(s,area*scale/s/s);
                    for(int side=0;side<2;side++){
                        bool l=side?(i+1==nx||!cell[i+1][j]):(!i||!cell[i-1][j]);
                        if(!l)continue;
                        for(int h=0;h<2;h++){
                            bool b=h?(j+1==ny||!cell[i][j+1]):(!j||!cell[i][j-1]);
                            if(!b)continue;
                            // Each signed convex corner requires a distinct tile per direction.
                            // Use two diagonally opposed signs separately.
                            if(side==h)st.mark(side,s);
                        }
                    }
                }
                R++;
            }
            if(R>K)return true;
            for(int d=0;d<2;d++){
                int n=d?ny:nx,m=d?nx:ny;
                auto e0=d?y:x,e1=d?x:y;
                for(int i=0;i<m;i++){
                    I e[M+1],t[M];int r=0;
                    for(int j=0;j<=n;j++){
                        I s=j==n?0:(d?cell[i][j]:cell[j][i]);
                        if(s){
                            if(!r || s!=t[r-1]){e[r]=e0[j];t[r++]=s;}
                        }else if(r){
                            e[r]=e0[j];
                            int lab=d?labels[i][j-1]:labels[j-1][i];
                            stat[lab].add_chord(e,t,r,1+d,e1[i+1]-e1[i]);
                            r=0;
                        }
                    }
                }
            }
            for(int i=0;i<R;i++){
                I w=stat[i].value();
                if(w<0||w>goal/(z[k+1]-z[k]))return true;
                goal-=w*(z[k+1]-z[k]);
            }
        }
        return false;
    }
};
}
inline bool extra(const std::vector<std::array<long long,6>>& a,int K){
    using namespace extra_detail;
    for(auto b:a)for(auto t:b)if(t<0||t>500000)return false;
    cube_bound_detail::Grid g;
    if(g.run(a,K))return true;
    if(a.empty()||a.size()>256||K>47||K<=0)return false;
    for(int i=0;i<3;i++)if(g.n[i]>M||g.coord[i][g.n[i]]>500000)return false;
    Slice s{g,K};
    return s.cut(2)||s.cut(0)||s.cut(1);
}
