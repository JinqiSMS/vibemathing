#include "framework.hpp"
bool opposite(const Ex&a,const Ex&b,int&k,Boxes&r){
 L l=lcm(a.n,b.n),g=l/a.n,h=l/b.n;
 k=47-a.face.size()-b.face.size();
 for(auto [x,y,s]:a.face)for(auto [X,Y,S]:b.face){
    L x0=max(g*x,h*X),x1=min(g*(x+s),h*(X+S)),y0=max(g*y,h*Y),y1=min(g*(y+s),h*(Y+S));
    if(x0>=x1||y0>=y1)continue;
    if(g*s+h*S>l)return false;
    if(g*s+h*S<l)r.push_back({x0,y0,g*s,x1,y1,l-h*S});
 }
 return true;
}
void line(int index,int i,int j,const Ex &f,const Ex &b,int k) {
 cout<<index<<' '<<i<<' '<<j<<' '<<f.w<<' '<<b.w<<' '<<k<<' '<<lcm(f.n,b.n)<<'\n';
}
int main(int argc,char**argv){
 int lo=atoi(argv[1]),up=atoi(argv[2]);dbload();
 long long tried=0,kept=0;
 map<int,vector<int>> opp;
 for(int i=0;i<(int)orig.size();i++)if(orig[i].w<=18)opp[orig[i].w].push_back(i);
 for(int index=0;index<(int)orig.size();index++){
   auto&f=orig[index];int w=f.w;
   if(w<lo||w>up)continue;
   Boxes pool;
   for(auto [x,y,s]:f.face)pool.push_back({x,y,s,x+s,y+s,f.n});
   if(ruled(pool,47-f.face.size()))continue;
   set<Face> seen;
   for(int i: {0,1,4,5}){
     Ex a={f.n,w,orient(f.face,i,f.n)};
     if(seen.count(a.face))continue;
     seen.insert(a.face);seen.insert(orient(a.face,2,f.n));
     auto& nb=db[edge(a.face)];
     bool sym=orient(a.face,2,f.n)==a.face;
     for(int j=0;j<(int)nb.size();j++){
       auto &b=nb[j];
       if(b.w<w||4*b.w+2*w>102) continue;
       if(sym&&orient(b.face,2,b.n)<b.face)continue;
       Boxes r;int k;tried++;
       if(!overlay(a,b,k,r)||ruled(r,k))continue;
       line(index,i,j,a,b,k);kept++;
     }
   }
   for(int u=w;u+w<=22;u++)for(auto j:opp[u])if(j>=index||u>w){
     auto&b=orig[j];
     set<Face> done;
     for(int i=0;i<8;i++){
      auto ar=orient(f.face,i,f.n);if(!done.insert(ar).second)continue;
      Ex a={f.n,w,ar};
      Boxes r;int k;tried++;
      if(!opposite(a,b,k,r)||ruled(r,k))continue;
      line(index,8+i,j,a,b,k);kept++;
     }
   }
   if(index%100==0)cerr<<index<<" "<<tried<<" "<<kept<<" "<<clock()/1e6<<endl;
 }
 cerr<<tried<<" "<<kept<<" "<<clock()/1e6<<endl;
}
