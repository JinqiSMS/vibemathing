#include "bxforce.hpp"
int goal=41;
struct Panel{int n,w,X,Y; Tiles tiles;};
vector<Panel> p;
using V=vector<int>;
map<tuple<int,int,V>,vector<Panel>> edges;
V edge(Tiles const&t){
 V e;int g=0;for(auto [x,y,s]:t)if(y==0){e.push_back(s);g=gcd(g,s);}
 for(auto &v:e)v/=g;return e;
}
void read(string file,int X){
 ifstream in(file);
 int n,k;
 while(in>>n>>k){
   Tiles t(k);
   int w=k;
   for(auto &[x,y,s]:t){in>>x>>y>>s;w+=x&&y&&x+s<n*X&&y+s<n;}
   p.push_back({n,w,X,1,t});
   set<Tiles> all;
   for(int d=0;d<8;d++){
     auto f=t;
     for(auto &[x,y,s]:f){
       if(d&1)x=n*X-x-s;
       if(d&2)y=n-y-s;
       if(d&4)swap(x,y);
     }
     sort(f.begin(),f.end());
     if(!all.insert(f).second)continue;
     int A=d&4?1:X,B=d&4?X:1;
     edges[{A,B,edge(f)}].push_back({n,w,A,B,f});
   }
 }
}
int main(){
 maxk=10;
 int lo=4,hi=15,M=16;
 read("db19.txt",1);assert(p.size()==53937);read("bxrect16all.txt",2);assert(p.size()==57514);
 vector<Panel> opp; for(auto &b:p)if(b.X==1&&b.w<=19){
    set<Tiles> rot;
    for(int d=0;d<8;d++){auto u=b.tiles;for(auto &[x,y,s]:u){
       if(d&1)x=b.n-x-s;if(d&2)y=b.n-y-s;if(d&4)swap(x,y);
    }sort(u.begin(),u.end());if(rot.insert(u).second)opp.push_back({b.n,b.w,1,1,u});}
   }
   int pend=0; long long tried=0;
 for(auto&a:p){
   idx++; if(a.w<lo||a.w>hi||(a.X==2&&a.w==8))continue;

   int n=a.n, X=a.X,Y=1,Z=3-X;
   Boxes start;
   int K=goal-a.tiles.size();
   for(auto [x,y,s]:a.tiles)start.push_back({x,y,s,x+s,y+s,n*Z});
   if(ruled(start,K))continue;
   array<Tiles,4> sides;
   int total=2*a.w;
   int minb[4];
   vector<Panel>*near[4];int order[4]={0,1,2,3};
   for(int d=0;d<4;d++){
     sides[d]=a.tiles;
     int L=d&1?X:Y,W=d&1?Y:X;
     minb[d]=max(a.w, W*Z==2?8:4);
     total+=minb[d];
     for(auto &[x,y,s]:sides[d]){
       if(d&1)swap(x,y);
       if(d&2)y=n*L-y-s;
     }
     sort(sides[d].begin(),sides[d].end());
     near[d]=&edges[{W,Z,edge(sides[d])}];
   }
   sort(order,order+4,[&](int l,int r){return near[l]->size()<near[r]->size();});
   int target=2*goal+8;
   for(int j=a.w;j<=19 && total<=target;j++)for(int d:order)if(total<=target&&minb[d]==j){
     int L=d&1?X:Y, W=d&1?Y:X;
     if(W*Z==2&&j>M)continue;
     if(W*Z==2 && j==8){minb[d]++;total++;continue;}
     bool ok=true;
     for(auto&b:*near[d])if(b.w==j){
       int l=lcm(n,b.n),g=l/n,h=l/b.n;
       Boxes u;
       for(auto [x,y,s]:sides[d])u.push_back({x*g,y*g,s*g,(x+s)*g,(y+s)*g,Z*l});
       int k=K;bool cross=false;
       for(auto[x,z,s]:b.tiles)if(z){
         B cube={x*h,0,z*h,(x+s)*h,s*h,(z+s)*h};
         if(!inside(u,cube)){cross=true;break;}
         subtractBox(u,cube);k--;
       }
       if(cross)continue;
       tried++;
       Restrict R;R.n=l;R.wbox={l*W,l*L,l*Z};for(int i=0;i<6;i++)R.w[i]=max(a.w,(i/2==0?L*Z:i/2==1?W*Z:W*L)==2?8:4);
       R.w[2]=j;
       for(auto[x,y,s]:sides[d])R.place({x*g,y*g,0,(x+s)*g,(y+s)*g,s*g});
       for(auto[x,z,s]:b.tiles)if(z)R.place({x*h,0,z*h,(x+s)*h,s*h,(z+s)*h});
       assert(!R.w[4]&&!R.w[2]);
       limitN=nnode+200000;
       try{deep(u,k,R);}catch(int t){if(t==1)throw;ok=false;break;}
     }
     if(ok){minb[d]++;total++;}
   }
   if(total<=target && X==1){
      int need=goal*2+8-accumulate(minb,minb+4,0)-a.w;
      bool all=need<=19;
      for(auto &b:opp)if(all && b.X==1&& b.w>=a.w&&b.w<=need){
         int l=lcm(a.n,b.n),g=l/a.n,h=l/b.n;
         Boxes r;
         for(auto [x,y,s]:a.tiles)r.push_back({x*g,y*g,s*g,(x+s)*g,(y+s)*g,2*l});
         Restrict R;R.n=l;R.wbox={l,l,2*l};
         R.w[0]=minb[1];R.w[1]=minb[3];R.w[2]=minb[0];R.w[3]=minb[2];
         R.w[4]=a.w;R.w[5]=b.w;
         for(auto[x,y,s]:a.tiles)R.place({x*g,y*g,0,(x+s)*g,(y+s)*g,s*g});
         for(auto[x,y,s]:b.tiles){
           B c={x*h,y*h,2*l-s*h,(x+s)*h,(y+s)*h,2*l};
           R.place(c);subtractBox(r,c);
         }
         limitN=nnode+200000;
         try{deep(r,K-b.tiles.size(),R);}catch(int t){if(t==1)throw;all=false;}
      }
      if(all)total=target+1;
   }
   if(total<=target){
      Restrict R; R.n=n;R.wbox={X*n,n,Z*n};
      R.w[0]=minb[1];R.w[1]=minb[3];R.w[2]=minb[0];R.w[3]=minb[2];
      R.w[4]=R.w[5]=a.w;
      for(auto[x,y,s]:a.tiles)R.place({x,y,0,x+s,y+s,s});
      limitN=nnode+200000;
      try{deep(start,K,R);total=target+1;}catch(int t){if(t==1)throw;}
   }
   if(total<=target){pend++;cout<<idx<<" "<<X<<" "<<a.w<<" "<<K<<" "<<total<<endl;}
   if(idx<5||idx%100==0)cerr<<"progress "<<idx<<" p "<<pend<<" tried "<<tried<<" nodes "<<nnode<<" t "<<clock()/1e6<<endl;
 }
 cerr<<"done "<<idx<<" p "<<pend<<" tried "<<tried<<" nodes "<<nnode<<" t "<<clock()/1e6<<endl;
 return pend?2:0;
}
