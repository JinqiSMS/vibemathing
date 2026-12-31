#pragma once
#include <climits>
#ifndef EXTRA_HAS_PLANE
#include "fast.hpp"
#endif
#include "extra.hpp"
#include <map>
#include <limits>
namespace extra_exact_detail {
using namespace extra_detail;
using Pt=std::array<I,3>;
using Rect=std::array<I,4>;
using Cells=std::vector<Rect>;
using Sig=std::vector<Pt>;
constexpr int maxord=7;
struct Tiling{I mul;std::vector<Pt> tiles;I s;};
struct Cache{int next=1;std::vector<Tiling> plans;};
inline std::map<Sig,Cache> database;
inline I estimate(int count,I area){
    I x=std::max<I>(1,I(std::sqrt(double(area)/count)*4096));
    W v=(W(3*count)*x*x-W(area)*4096*4096)*scale*4096/(W(2)*x*x*x);
    return I(v);
}
struct Area : Slice {
    bool cutExact(int axis){
        int u=(axis+1)%3,v=(axis+2)%3;
        auto x=g.coord[u],y=g.coord[v],z=g.coord[axis];
        int nx=g.n[u],ny=g.n[v],nz=g.n[axis];
        I goal=K*scale;
        bool seen[M][M];
        for(int k=0;k<nz;k++){
            for(int i=0;i<nx;i++)for(int j=0;j<ny;j++){
                cell[i][j]=g.cap[k*g.stride[axis]+i*g.stride[u]+j*g.stride[v]];
                seen[i][j]=false;
            }
            for(int a=0;a<nx;a++)for(int b=0;b<ny;b++)if(cell[a][b]&&!seen[a][b]){
                int ids[M*M],end=0;
                seen[a][b]=true;ids[end++]=a*M+b;
                I ar=0,vol=0,cost=0,minx=x[a],miny=y[b],maxx=0,maxy=0,capmax=0;
                for(int p=0;p<end;p++){
                    int i=ids[p]/M,j=ids[p]%M;
                    auto push=[&](int i,int j){if(i>=0&&i<nx&&j>=0&&j<ny&&!seen[i][j]&&cell[i][j]){
                        seen[i][j]=true;ids[end++]=i*M+j;
                    }};
                    push(i-1,j);push(i+1,j);push(i,j-1);push(i,j+1);
                    I area=(x[i+1]-x[i])*(y[j+1]-y[j]);
                    miny=std::min(miny,y[j]);maxy=std::max(maxy,y[j+1]);maxx=std::max(maxx,x[i+1]);
                    ar+=area;
                    I s=cell[i][j];capmax=std::max(capmax,s);
                    vol+=area*scale/s/s;
                    cost+=area*scale/s/s/s;
                }
                int low=std::max<I>(1,std::min<I>(50,(vol+scale-1)/scale));
                if(vol>K*scale)return true;
                I width=maxx-minx,height=maxy-miny;
                I need=std::max(cost,estimate(low,ar));
                if(low<=maxord && !(width==height&&width*height==ar&&capmax==width&&width<capUnit)){
                    Sig sig;I d=0;
                    auto yes=[&](int i,int j){return i>=0&&i<nx&&j>=0&&j<ny&&cell[i][j]!=0;};
                    for(int p=0;p<end;p++){
                        int i=ids[p]/M,j=ids[p]%M;
                        for(int v=0;v<2;v++)for(int u=0;u<2;u++){
                            int e=2*u-1,f=2*v-1;
                            bool h=yes(i+e,j),s=yes(i,j+f);
                            if((!h&&!s)||(h&&s&&!yes(i+e,j+f))){
                                I X=x[i+u]-minx,Y=y[j+v]-miny;
                                sig.push_back({X,Y,e*f*(h?-1:1)});
                                d=std::gcd(d,X);d=std::gcd(d,Y);
                            }
                        }
                    }
                    for(auto &p:sig){p[0]/=d;p[1]/=d;}
                    std::sort(sig.begin(),sig.end());
                    auto &entry=database[sig];int previous=0;
                    I best=LLONG_MAX;
                    for(int h=low;h<=maxord;h++){
                        if(estimate(h,ar)>=best)break;
                        if(entry.next<=h){
                            Cells rects;
                            std::vector<I> XX,YY;
                            for(auto p:sig){XX.push_back(p[0]);YY.push_back(p[1]);}
                            std::sort(YY.begin(),YY.end());
                            for(int x=1;x<int(XX.size());x++)if(XX[x-1]<XX[x])
                            for(int y=1;y<int(YY.size());y++)if(YY[y-1]<YY[y]){
                                int sum=0;
                                for(auto p:sig)if(p[0]<XX[x]&&p[1]<YY[y])sum+=p[2];
                                if(sum)rects.push_back({XX[x-1],YY[y-1],XX[x],YY[y]});
                            }
                            for(;entry.next<=h;entry.next++)plane(rects,entry.next,[&](I g,const Sig& t){
                                I n=0;for(auto p:t)n+=scale*g/p[2];
                                entry.plans.push_back({g,t,n});
                            });
                        }
                        for(;previous<int(entry.plans.size());previous++){
                            auto &t=entry.plans[previous];
                            if(int(t.tiles.size())>h)break;
                            if(int(t.tiles.size())<low||t.s/d>=best)continue;
                            bool accept=true;
                            for(auto p:t.tiles){
                                if(p[2]*d>capmax*t.mul||p[2]*d>=capUnit*t.mul){accept=false;break;}
                                for(int cc=0;cc<end;cc++){
                                    int i=ids[cc]/M,j=ids[cc]%M;
                                    if(cell[i][j]*t.mul>=p[2]*d)continue;
                                    if((x[i]-minx)*t.mul<(p[0]+p[2])*d&&(x[i+1]-minx)*t.mul>p[0]*d&&
                                       (y[j]-miny)*t.mul<(p[1]+p[2])*d&&(y[j+1]-miny)*t.mul>p[1]*d){accept=false;break;}
                                }
                                if(!accept)break;
                            }
                            if(accept)best=t.s/d;
                        }
                    }
                    need=std::max(need,std::min(best,estimate(maxord+1,ar)));
                }
                if(need>goal/(z[k+1]-z[k]))return true;
                goal-=need*(z[k+1]-z[k]);
            }
        }
        return false;
    }
};
}
inline bool extra_exact(const std::vector<std::array<long long,6>>& a,int K){
    using namespace extra_detail;
    for(auto b:a)for(auto t:b)if(t<0||t>500000)return false;
    cube_bound_detail::Grid g;
    if(g.run(a,K))return true;
    if(a.empty()||a.size()>256||K>47||K<=0)return false;
    for(int i=0;i<3;i++)if(g.n[i]>M||g.coord[i][g.n[i]]>500000)return false;
    extra_exact_detail::Area s{{g,K}};
    return s.cut(2)||s.cut(0)||s.cut(1)||s.cutExact(2)||s.cutExact(0)||s.cutExact(1);
}
