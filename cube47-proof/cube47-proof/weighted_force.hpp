#pragma once
// Include after the definitions of Front, T, B, Boxes, shape and inside().
// Return true if all remaining completions must contain a member of out.
// An empty set then means no completion is possible.
inline bool forcedCubes(const Boxes &a,const T &lo,const T &hi,L g,
 const shape<3>&key,const std::vector<Front>&ff,int K,Boxes &out){
    struct Point {T p; int id,coeff;Boxes choices;};
    std::vector<Point> pts;
    int nf=ff.size(),total=0;
    for(auto t:key){
        if(t[3]==0||t[0]<=0||t[1]<=0||t[2]<=0||t[0]*g>=hi[0]-lo[0]||
            t[1]*g>=hi[1]-lo[1]||t[2]*g>=hi[2]-lo[2])continue;
        pts.push_back({{lo[0]+t[0]*g,lo[1]+t[1]*g,lo[2]+t[2]*g},nf,int(t[3]),{}});
    }
    for(int i=0;i<nf;i++){
        auto &f=ff[i];total+=f.bound();
        std::array<L,2> l,h;L s;
        auto cc=keyOf<2>(f.tab->r,l,h,s);
        for(auto v:cc){
           T p;
           p[f.d]=f.z;
           p[f.x]=f.l[0]+(l[0]+s*v[0])*f.g;
           p[f.y]=f.l[1]+(l[1]+s*v[1])*f.g;
           if(p[f.x]==lo[f.x]||p[f.x]==hi[f.x]||p[f.y]==lo[f.y]||p[f.y]==hi[f.y])continue;
           pts.push_back({p,i,(f.e?-1:1)*int(v[2]),{}});
        }
    }
    std::vector<int> depth(nf+1);
    auto score=[&](int i,int n){
        if(i==nf)return 60*n;
        const auto &f=ff[i];
        int raised=30*f.next-10*f.corners-15*std::min(f.next,f.spans)+30*n;
        if(!f.todo.empty())raised=std::min(raised,f.todo.begin()->first);
        return std::max(f.bound(),raised);
    };
    for(auto&p:pts)depth[p.id]+=std::abs(p.coeff);
    int limit=total;
    for(int i=0;i<=nf;i++)limit+=score(i,depth[i])-score(i,0);
    if(limit<=60*K)return false;
    std::fill(depth.begin(),depth.end(),0);
    auto generate=[&](const Point &e,Boxes &candidate,const Point *other){
        const T& p=e.p;
        for(unsigned dir=0;dir<8;dir++){
            if((__builtin_popcount(dir)%2)!=(e.coeff<0))continue;
            L distance=LLONG_MAX,s=0;
            for(int h=0;h<3;h++){
                bool flip=(dir>>h)&1;
                distance=std::min(distance,flip?p[h]-lo[h]:hi[h]-p[h]);
                if(other&&p[h]!=other->p[h]){
                   L delta=flip?p[h]-other->p[h]:other->p[h]-p[h];
                   if(delta<=0||(s&&s!=delta)){distance=0;break;}
                   s=delta;
                }
            }
            if(!distance)continue;
            if(!other)s=distance; // must reach another side of the bounding box
            if(!s||s>distance)continue;
            B cube;
            for(int h=0;h<3;h++){
                cube[h]=p[h]-s*((dir>>h)&1);
                cube[h+3]=cube[h]+s;
            }
            if(inside(a,cube))candidate.push_back(cube);
        }
    };
    for(auto &e:pts)generate(e,e.choices,nullptr);
    std::sort(pts.begin(),pts.end(),[&](auto &e,auto &f){
        return e.choices.size()*std::abs(f.coeff)*(1+(f.id==nf))<
               f.choices.size()*std::abs(e.coeff)*(1+(e.id==nf));
    });
    std::vector<Point*> prev;
    for(auto &e:pts){
        int i=e.id;
        int gain=score(i,depth[i]+std::abs(e.coeff))-score(i,depth[i]);
        depth[i]+=std::abs(e.coeff);
        total+=gain;
        for(auto t:e.choices)out.push_back(t);
        for(auto *r:prev)if(r->id==i)generate(e,out,r);
        prev.push_back(&e);
        if(total>60*K)break;
    }
    if(total<=60*K)return false;
    std::sort(out.begin(),out.end());
    out.erase(std::unique(out.begin(),out.end()),out.end());
    return true;
}
