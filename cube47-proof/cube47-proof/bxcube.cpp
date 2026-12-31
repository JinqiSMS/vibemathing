#include <bits/stdc++.h>
using namespace std;
using L=long long;
using Boxes=vector<array<L,6>>;
using B=array<L,6>;
using P=array<L,4>;
using T=array<L,3>;
using Rects=vector<P>;
using Tiles=vector<T>;
#include "fast.hpp"
#include "bounds.hpp"
#include "frontbound.hpp"
template<int D> using shape=vector<array<L,D+1>>;
template<int D> shape<D> keyOf(const vector<array<L,D*2>>&a,array<L,D>&l,array<L,D>&h,L&g){
    l.fill(LLONG_MAX);h.fill(LLONG_MIN);
    shape<D> pts; pts.reserve(a.size()<<D);
    for(auto &b:a){
        for(int d=0;d<D;++d)l[d]=min(l[d],b[d]),h[d]=max(h[d],b[d+D]);
        for(int u=0;u<1<<D;u++){
            array<L,D+1> p;
            for(int d=0;d<D;d++)p[d]=b[d+D*(u>>d&1)];
            p[D]=1-2*(__builtin_popcount(u)%2);
            pts.push_back(p);
        }
    }
    sort(pts.begin(),pts.end());
    size_t k=0;g=0;
    for(size_t i=0;i<pts.size();){
        auto p=pts[i++];
        while(i<pts.size() && equal(p.begin(),p.begin()+D,pts[i].begin()))p[D]+=pts[i++][D];
        if(p[D]){
            for(int d=0;d<D;d++){p[d]-=l[d];g=gcd(g,p[d]);}
            pts[k++]=p;
        }
    }
    pts.resize(k);
    for(auto&p:pts)for(int d=0;d<D;d++)p[d]/=g;
    return pts;
}
bool touch(P a,P b){
    L x=min(a[2],b[2])-max(a[0],b[0]),y=min(a[3],b[3])-max(a[1],b[1]);
    return x>=0&&y>=0&&x+y>0;
}
void subtractBox(Boxes &a,B c){
    for(int i=int(a.size())-1;i>=0;i--){
        B b=a[i],u;int d=0;
        for(;d<3;d++)if((u[d]=max(b[d],c[d]))>=(u[d+3]=min(b[d+3],c[d+3])))break;
        if(d<3)continue;
        a[i]=a.back();a.pop_back();
        for(int j=0;j<3;j++){
            if(b[j]<u[j]){a.push_back(b);a.back()[j+3]=u[j];b[j]=u[j];}
            if(b[j+3]>u[j+3]){a.push_back(b);a.back()[j]=u[j+3];b[j+3]=u[j+3];}
        }
    }
}
bool inside(const Boxes&a,B c){
    L s=c[3]-c[0]; __int128 v=(__int128)s*s*s;
    for(const auto &b:a){
        L x=min(b[3],c[3])-max(b[0],c[0]);if(x<=0) continue;
        L y=min(b[4],c[4])-max(b[1],c[1]);if(y<=0) continue;
        L z=min(b[5],c[5])-max(b[2],c[2]);if(z>0)v-=(__int128)x*y*z;
    }
    return v==0;
}
struct Plan{L g;Tiles t;};
using Plans=vector<Plan>;
struct Table{Rects r;map<int,Plans> data;int complexity;};
map<shape<2>,Table> pcache;
long long hits[50], misses[50],ncall,nnode,ntile;
int maxk=9,idx=0;
struct Front{
    int d,e,x,y;
    Table* tab;
    array<L,2> l,h;
    L z,g;
    int corners, spans,lower,base; bool shortaxis; int inside; bool whole;
    int next=1;
    multimap<int,pair<L,Boxes>> todo;
    int cost(int k)const{
        return max(10*k,30*k-10*corners - (shortaxis?15*min(k,spans):0) +30*max(0,inside-spans));
    }
    int bound()const{return max(base,min(cost(next),todo.empty()?100000:todo.begin()->first));}
};
Rects unpack(const shape<2>&key){
    vector<L> X,Y;Rects r;
    for(auto p:key)X.push_back(p[0]),Y.push_back(p[1]);
    sort(Y.begin(),Y.end());
    for(size_t i=1;i<X.size();i++)if(X[i-1]<X[i]){
        for(size_t j=1;j<Y.size();j++)if(Y[j-1]<Y[j]){
            int sum=0; for(auto p:key)if(p[0]<X[i]&&p[1]<Y[j])sum+=p[2];
            if(sum)r.push_back({X[i-1],Y[j-1],X[i],Y[j]});
        }
    }
    return r;
}
vector<Front> fronts(const Boxes&a,T lo,T hi){
    vector<Front> out;
    L w=min({hi[0]-lo[0],hi[1]-lo[1],hi[2]-lo[2]});
    for(int d=0;d<3;d++)for(int e=0;e<2;e++){
        int x=(d+1)%3,y=(d+2)%3;
        L z=(e?hi:lo)[d];Rects parts;
        for(const B &b:a)if(b[d+3*e]==z)parts.push_back({b[x],b[y],b[x+3],b[y+3]});
        while(parts.size()){
            Rects r={parts.back()};parts.pop_back();
            for(size_t i=0;i<r.size();i++)for(int j=int(parts.size())-1;j>=0;j--)if(touch(r[i],parts[j])){
                r.push_back(parts[j]);parts[j]=parts.back();parts.pop_back();
            }
            auto &f=out.emplace_back();
            f.d=d;f.e=e;f.x=x;f.y=y;f.z=z;
            auto key=keyOf<2>(r,f.l,f.h,f.g);
            auto [it,ins]=pcache.try_emplace(key);
            f.tab=&it->second;
            __int128 area=0;
            f.corners=0;f.shortaxis=(hi[d]-lo[d]==w);
            for(auto b:r){
                area+=(__int128)(b[2]-b[0])*(b[3]-b[1]);
                f.corners+=((b[0]==lo[x])+(b[2]==hi[x]))*((b[1]==lo[y])+(b[3]==hi[y]));
            }
            if(ins)f.tab->r=unpack(key);
            L m=min({w,f.h[0]-f.l[0],f.h[1]-f.l[1]});
            f.spans=(int)min<__int128>(50,area/((__int128)w*w));
            auto need=(area-1)/((__int128)m*m)+1;
            f.next=int(min<__int128>(need,50));
            f.whole=(f.corners==4 && key.size()==4);
            f.inside=0;
            if(f.l[0]>lo[x] && f.l[1]>lo[y] && f.h[0]<hi[x] && f.h[1]<hi[y])f.inside=48;
            if(f.inside==48)f.inside=f.next;
            auto [nk,ni,ns]=frontbound(r,lo[x],lo[y],hi[x],hi[y],hi[d]-lo[d]);
            f.next=max(f.next,nk);f.inside=max(f.inside,ni);f.spans=min(f.spans,ns);
            if(area==(__int128)f.spans*w*w&&f.next>f.spans)--f.spans;
            f.base=0;
            f.tab->complexity=key.size();
        }
    }
    int axes=0;
    for(int d=0;d<3;d++)if(hi[d]-lo[d]==w){
        axes++;
        for(int e=0;e<2;e++){
           int tot=0;for(auto& f:out)if(f.d==d&&f.e==e)tot+=f.spans;
           if(tot==0)for(auto& f:out)f.spans=0;
        }
    }
    if(axes==3 && a.size()>0 && (out.size()!=6||!all_of(out.begin(),out.end(),[](auto&f){return f.whole;})))
        for(auto&f:out)f.spans=0;
    return out;
}
void extend(Front &f,const Boxes&a,T lo,T hi,int K){
    int k=f.next++;
    auto [it,ins]=f.tab->data.try_emplace(k);
    if(ins){
        ++misses[k];set<pair<L,Tiles>>ans;
        if(false)cerr<<"plan "<<idx<<" k "<<k<<" "<<f.tab->complexity<<" "<<nnode<<" : "<<flush;
        plane(f.tab->r,k,[&](L g,Tiles t){
            sort(t.begin(),t.end());L h=g;
            for(auto b:t)for(L u:b)h=gcd(h,u);
            for(auto &b:t)for(auto &u:b)u/=h;
            ans.insert({g/h,t});
        });
        for(auto &p:ans)it->second.push_back({p.first,p.second});
        if(false)cerr<<ans.size()<<"\n";
    }
    ++hits[k];
    for(const Plan&p:it->second){
        L s=gcd(f.g,p.g),g=p.g/s,h=f.g/s;
        int c=0;Boxes b;
        for(auto u:p.t){
            B cube;
            L w=u[2]*h;
            cube[f.x]=f.l[0]*g+u[0]*h;cube[f.y]=f.l[1]*g+u[1]*h;cube[f.d]=f.z*g-f.e*w;
            int faces=0;
            for(int j=0;j<3;j++){
                cube[j+3]=cube[j]+w;
                if(cube[j]<lo[j]*g||cube[j+3]>hi[j]*g){faces=-1;break;}
                faces+=(cube[j]==lo[j]*g)+(cube[j+3]==hi[j]*g);
            }
            if(faces<0)break;
            int hit[3];
            for(int j=0;j<3;j++)hit[j]=(cube[j]==lo[j]*g)+(cube[j+3]==hi[j]*g);
            if(faces<=2||faces>=5)c+=60/faces;
            else if(hit[0]*hit[1]*hit[2]) c+=30-10*hit[f.x]*hit[f.y];
            else c+=hit[f.d]==2?15:30;
            b.push_back(cube);
        }
        if(b.size()!=p.t.size()||c<f.base)continue;
        Boxes ac=a;
        for(auto &v:ac)for(auto &u:v)u*=g;
        bool ok=true;
        for(auto v:b)if(!inside(ac,v)){ok=false;break;}
        if(ok)f.todo.emplace(c,make_pair(g,move(b)));
    }
}
map<shape<3>,unsigned long long> cache3;
int goal=40;long long countG=0;int nblocks=0;
void deep(Boxes a,int K){
    ncall++;
    if(a.empty()){
        if(K==0){cerr<<"SOLUTION "<<idx<<endl;throw 1;}
        return;
    }
    if(K<=0)return;
    T lo,hi;L g;
    auto key=keyOf<3>(a,lo,hi,g);
    if(key.size()>8u*K)return;
    if(key.size()==8&&hi[0]-lo[0]==hi[1]-lo[1]&&hi[0]-lo[0]==hi[2]-lo[2]){
        if(K==1)throw 1;
        if(K<8)return;
    }
    if(goal==40 && key.size()==8){
        T s;for(int d=0;d<3;d++)s[d]=hi[d]-lo[d];sort(s.begin(),s.end());
        if(s[0]==s[2] && (K==33||K==26||K==19||K==12))return;
        if(s[0]*2==s[2] && (s[1]==s[0] || s[1]==s[2])){
            int mod=K+(s[1]==s[0]?6:4);
            if(mod==33||mod==26||mod==19||mod==12||(s[1]==s[0]&&K==34))return;
        }
    }
    if(ruled(a,K))return;
    auto &memo=cache3[key];
    if(memo&(1ULL<<K))return;
    nnode++;
    auto ff=fronts(a,lo,hi);
    for(;;){
        int total=0,best=INT_MAX,pos=-1,op=0;
        for(int i=0;i<(int)ff.size();i++){
            auto &f=ff[i];int v=f.bound();
            total+=v;
            bool solve=!f.todo.empty() && f.todo.begin()->first<=f.cost(f.next);
            int score=solve?(v/5+2): (f.next*6-6);
            if(!solve&& f.tab->data.count(f.next))score-=8;
            if(!solve){
                if(f.next>K) {if(f.todo.empty())return; solve=true;}
                else if(f.next>maxk)continue;
            }
            if(score<best){best=score;pos=i;op=solve;}
        }
        if(total>60*K)break;
        if(pos<0){
            if(nblocks++<100){cerr<<idx<<" K "<<K<<" total "<<total<<" boxes "<<a.size()<<endl;for(auto q:a){for(auto w:q)cerr<<w<<" ";cerr<<endl;}}throw 2;
        }
        auto&f=ff[pos];
        if(op){
            auto it=f.todo.begin();auto [mul,b]=move(it->second);f.todo.erase(it);
            Boxes sub=a;
            for(auto&v:sub)for(L&u:v)u*=mul;
            for(auto &cu:b)subtractBox(sub,cu);
            try{deep(move(sub),K-b.size());}
            catch(int t){throw;}
        }else extend(f,a,lo,hi,K);
    }
    memo|=1ULL<<K;
}
using Face=vector<T>;
struct Ex{L n;int w; Face face;};
vector<Ex> orig;
map<vector<int>,vector<Ex>> db;
vector<int> edge(const Face& f){
 vector<int> e;
 for(auto [x,y,s]:f)if(!y)e.push_back(s);
 int g=0;for(int s:e)g=gcd(g,s);for(int &s:e)s/=g;
 return e;
}
Face orient(Face f,int d,L n){
 for(auto &[x,y,s]:f){
   if(d&1)swap(x,y);
   if(d&2)x=n-x-s;
   if(d&4)y=n-y-s;
 }
 sort(f.begin(),f.end());
 return f;
}
void dbload(){
 int n,k;
 while(cin>>n>>k){
  Face f(k);int w=k;
  for(auto &[x,y,s]:f){cin>>x>>y>>s; w+=x&&y&&x+s<n&&y+s<n;}
  orig.push_back({n,w,f});
  set<Face> a;
  for(int i=0;i<8;i++)a.insert(orient(f,i,n));
  for(auto&v:a)db[edge(v)].push_back({n,w,v});
 }
}
void cut(Boxes &a,B c){
    for(int i=int(a.size())-1;i>=0;i--){
        B b=a[i],u;int d=0;
        for(;d<3;d++)if((u[d]=max(b[d],c[d]))>=(u[d+3]=min(b[d+3],c[d+3])))break;
        if(d<3)continue;
        a[i]=a.back();a.pop_back();
        for(int j=0;j<3;j++){
            if(b[j]<u[j]){a.push_back(b);a.back()[j+3]=u[j];b[j]=u[j];}
            if(b[j+3]>u[j+3]){a.push_back(b);a.back()[j]=u[j+3];b[j+3]=u[j+3];}
        }
    }
}
bool overlay(const Ex&A,const Ex&B0,int&k,Boxes&r){
 L l=lcm(A.n,B0.n),g=l/A.n,h=l/B0.n;
 k=goal-A.face.size();
 for(auto [x,y,s]:A.face)r.push_back({g*x,g*y,g*s,g*(x+s),g*(y+s),l});
 for(auto [x,z,s]:B0.face)if(z){
   for(auto [i,j,t]:A.face)if(h*x<g*(i+t)&&g*i<h*(x+s)&&g*j<h*s&&h*z<g*t)return false;
   cut(r,{x*h,0,z*h,(x+s)*h,s*h,(z+s)*h});k--;
 }
 return true;
}
int main(int argc,char**argv){
  goal=atoi(argv[7]);dbload();
  int low=atoi(argv[1]),high=atoi(argv[2]),M=atoi(argv[3]);maxk=atoi(argv[4]);
  int mod=argc>5?atoi(argv[5]):1,off=argc>6?atoi(argv[6]):0;
  long long tried=0,blocked=0,unk=0;
  int nt[18]{},bad[18]{};
  for(auto&f:orig){
    idx++;int w=f.w;
    if(w<low||w>high||idx%mod!=off)continue;
    if(goal==40){maxk=(idx<=4||idx==13||idx==27)?11:9;} if(idx%250==0)cerr<<idx<<" t "<<double(clock())/CLOCKS_PER_SEC<<" c "<<ncall<<" nodes "<<nnode<<" pairs "<<tried<<" blocked "<<blocked<<" unk "<<unk<<endl;
    nt[w]++;
    Boxes pool;
    for(auto [x,y,s]:f.face)pool.push_back({x,y,s,x+s,y+s,f.n});
    if(ruled(pool,goal-f.face.size()))continue;
    array<Ex,4> a;
    array<vector<Ex>*,4> nb;
    int bound[4]={w,w,w,w},num[4]={},order[4]={0,1,2,3};
    for(int i=0;i<4;i++){
       a[i]={f.n,w,orient(f.face,i%2+4*(i/2),f.n)};
       nb[i]=&db[edge(a[i].face)];
       for(auto&b:*nb[i])num[i]+=b.w>=w&&b.w<=M;
    }
    sort(order,order+4,[&](int x,int y){return num[x]<num[y];});
    auto total=[&](){return w+max(6,w)+accumulate(bound,bound+4,0);};
    for(int j=w;j<=M&&total()<=(2*goal+8);j++){
      for(int i:order){
        if(total()>(2*goal+8)||bound[i]!=j)continue;
        bool can=false;
        for(auto &b:*nb[i])if(b.w==j){
          Boxes r;int k;
          if(!overlay(a[i],b,k,r))continue;
          tried++;
          try{deep(move(r),k);}
          catch(int t){
            if(t==1) {cerr<<"possible solution "<<idx<<endl;return 1;}
            can=true;blocked++;break;
          }
        }
        if(can){}
        else bound[i]++;
      }
      for(int i:order)bound[i]=abs(bound[i]);
    }
    if(total()<=(2*goal+8)){
       bool ok=false;
       if(true)try{deep(pool,goal-f.face.size());ok=true;}catch(int t){if(t==1)return 1;}
       if(!ok){unk++;bad[w]++;cout<<idx<<" "<<w<<" "<<f.n<<" "<<f.face.size()<<endl;}
    }
  }
  for(int i=low;i<=high;i++)cerr<<i<<" : "<<nt[i]<<" residual "<<bad[i]<<endl;
  cerr<<idx<<" t "<<double(clock())/CLOCKS_PER_SEC<<" c "<<ncall<<" nodes "<<nnode<<" pairs "<<tried<<" blocked "<<blocked<<" unk "<<unk<<endl;
}
