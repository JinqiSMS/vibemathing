#include "prog.hpp"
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
       kt++;
       if(kt%2000==1)cerr<<idx<<" kt "<<kt<<" failed "<<failed<<" calls "<<ncall<<" nodes "<<nnode<<" plane "<<pcache.size()<<" t "<<clock()/1e6<<endl;
       if(cache3.size()>180000)cache3.clear();
       try {deep(move(r),k);}
       catch(int t){if(t==1){cerr<<"solution? "<<s<<endl;return 1;}failed++;cout<<s<<" "<<t<<endl;}
    }
    cerr<<"Done "<<kt<<" failed "<<failed<<" calls "<<ncall<<" nodes "<<nnode<<" t "<<clock()/1e6<<endl;
    for(int i=0;i<=maxk;i++)cerr<<i<<" "<<hits[i]<<" "<<misses[i]<<endl;
}
