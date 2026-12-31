#include "extra_L.hpp"
int main(int argc,char**argv){
  maxk=atoi(argv[1]);limitN=atoll(argv[2]);
  int l=argc>3?atoi(argv[3]):0,h=argc>4?atoi(argv[4]):INT_MAX;
  for(int type=0;type<2;type++){
    ifstream in(type?"bxrect15.txt":"first.txt");
    L n,k;
    while(in>>n>>k){
      Tiles base(k);for(auto &a:base)for(auto &u:a)in>>u;
      for(int rot=0;rot<(type?2:4);rot++){
        Tiles p=base;
        for(auto &[x,y,s]:p){
          if(!type && rot&2)swap(x,y);
          if(rot&1)x=(1+type)*n-x-s;
        }
        sort(p.begin(),p.end());
        int w=k;for(auto [x,y,s]:p)w+=x&&x+s<2*n&&y&&y+s<n;
        if(w>15)continue;
        static set<tuple<L,int,Tiles>> seen;
        Tiles q=p;for(auto &[x,y,s]:q)y=n-y-s;sort(q.begin(),q.end());
        if(!seen.emplace(n,type,min(p,q)).second)continue;
        ++idx; if(idx<l||idx>h)continue;
        Restrict R{n,{max(8,w),max(4,w+type),max(8,w),max(4,w+type),14,14},6};
        Boxes a={{0,0,0,2*n,n,n},{0,n,0,n,2*n,n}};
        for(auto [x,y,s]:p){
           B c=type?B{x,0,y,x+s,s,y+s}:B{2*n-s,x,y,2*n,x+s,y+s};
           R.place(c);subtractBox(a,c);
        }
        nnode=ncall=0;int r=0;maxk=idx==1?13:(idx==2||idx==2261?12:11);
        try{deep(a,42-k,R);}catch(int t){r=t;}
        if(r||nnode>20||idx%500==0)cerr<<idx<<" "<<type<<" "<<w<<" "<<k<<" "<<r<<" "<<ncall<<" "<<nnode<<" "<<clock()*1e-6<<endl;
        if(r){cout<<idx<<" "<<type<<" "<<n<<" "<<w<<" "<<k<<" "<<r<<" ";for(auto t:p)for(auto v:t)cout<<v<<" ";cout<<endl;}
      }
    }
  }
  cerr<<"end "<<idx<<" "<<clock()*1e-6<<endl;
}
