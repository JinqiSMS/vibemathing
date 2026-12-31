#include "comp.hpp"
#include "opp.hpp"
int main(int argc,char**argv){
    ios::sync_with_stdio(false);cin.tie(nullptr);
    ifstream stream("../db19.txt");cin.rdbuf(stream.rdbuf());dbload();
    int narg=atoi(argv[1]),id=atoi(argv[2]);maxk=atoi(argv[3]);int Kmin=atoi(argv[4]),Kmax=atoi(argv[5]);
    int kt=0,failed=0;
    ifstream input(argv[6]);
    string s;
    while(getline(input,s)){
       idx++;
       if(idx%narg!=id)continue;
       istringstream in(s);
       int i,j,p,w,v,k,n;in>>i>>p>>j>>w>>v>>k>>n;
       if(k<Kmin||k>Kmax)continue;
       auto&f=orig[i];Ex a={f.n,f.w,orient(f.face,p%8,f.n)};
       auto&b=(p>=8?orig[j]:db.at(edge(a.face))[j]);
       Boxes r;int kk;
       bool fit=p>=8?opposite(a,b,kk,r):overlay(a,b,kk,r);
       assert(kk==k&&fit&&b.w==v&&a.w==w);
       kt++;limitN=nnode+atoi(argv[7]);
       if(1)cerr<<idx<<" kt "<<kt<<" failed "<<failed<<" calls "<<ncall<<" nodes "<<nnode<<" plane "<<pcache.size()<<" t "<<clock()/1e6<<endl;
       if(cache3.size()>470000)cache3.clear();
       Restrict R;R.n=n;R.w[0]=R.w[1]=R.w[2]=R.w[3]=p<8?v:20;
       R.w[4]=w;R.w[5]=p<8?w:v;
       for(auto [x,y,s]:a.face){
         L g=n/a.n;
         R.place({x*g,y*g,0,(x+s)*g,(y+s)*g,s*g});
       }
       for(auto[x,y,s]:b.face){
         L g=n/b.n;
         if(p>=8)R.place({x*g,y*g,n-s*g,(x+s)*g,(y+s)*g,n});
         else if(y)R.place({x*g,0,y*g,(x+s)*g,s*g,(y+s)*g});
       }
       assert(!R.w[4]&&!R.w[p>=8?5:2]);
       if(argc>8)fill_n(R.w,6,0);
       try {deep(move(r),k,R);}
       catch(int t){if(t==1){cerr<<"solution? "<<s<<endl;return 1;}failed++;cout<<s<<" "<<t<<endl;}
    }
    cerr<<"Done "<<kt<<" failed "<<failed<<" calls "<<ncall<<" nodes "<<nnode<<" t "<<clock()/1e6<<endl;
    for(int i=0;i<=maxk;i++)cerr<<i<<" "<<hits[i]<<" "<<misses[i]<<endl;
}
